// Metcha Vitra: núcleo DSP (sin dependencias de Rack, para poder probarlo aparte).
//
// Red "Plexus" estéreo de 2 x 4 líneas de retardo realimentadas:
//  - PLEXUS  pasa de muchas rutas muy enredadas (reverb) a pocas rutas
//            independientes (eco multi-tap y, al máximo, un único eco).
//  - SIZE    tiempo entre rutas: tamaño de sala con PLEXUS bajo, tiempo de
//            repetición con PLEXUS alto. Continuo (los cambios desplazan el tono).
//  - DECAY   realimentación; al máximo es "super-infinito" (la red se
//            mantiene sola y crece hasta el saturador interno).
//  - DIFFUSE filtro + primeras reflexiones: de afilado (realce de agudos) a suave.
//  - COLOR   red de filtros en la realimentación: a la izquierda de la 1:00
//            oscurece con el tiempo, a la derecha aclara.
//  - COUPLE  de dual mono (L y R aislados) a L/R totalmente entrelazados.
//  - SKEW    desplazamientos L/R de PLEXUS, SIZE y COLOR.
#pragma once
#include <cmath>
#include <vector>
#include <algorithm>

namespace metcha {
namespace vitra {

static const int NL = 4;                 // líneas por canal
static const float PI = 3.14159265358979f;
static const float COLOR_NEUTRAL = 0.583f;   // la 1:00 en un knob de 300°
static const float VSIZE_MIN = 0.003f, VSIZE_MAX = 1.0f;  // segundos
static const float MAX_DELAY = 5.0f;    // segundos por línea (incluye ratio x4)
static const float WET_GAIN = 1.3f;      // nivel de la red en la mezcla
static const int CTL_BLOCK = 16;         // muestras entre recálculos de coeficientes

inline float clamp01(float x) { return std::min(std::max(x, 0.f), 1.f); }
inline float smoothstep(float x) { x = clamp01(x); return x * x * (3.f - 2.f * x); }
inline float lerp(float a, float b, float t) { return a + (b - a) * t; }

// Saturador suave: lineal hasta |x| = 1, luego tiende a ±2.
inline float soft(float x) {
	float a = std::fabs(x);
	if (a <= 1.f) return x;
	float e = a - 1.f;
	float y = 1.f + e / (1.f + e);
	return x < 0.f ? -y : y;
}

struct DelayLine {
	std::vector<float> buf;
	int mask = 0, w = 0;
	void init(int minLen) {
		int n = 1;
		while (n < minLen) n <<= 1;
		buf.assign(n, 0.f);
		mask = n - 1;
		w = 0;
	}
	void clear() { std::fill(buf.begin(), buf.end(), 0.f); }
	void push(float x) { buf[w] = x; w = (w + 1) & mask; }
	// Lectura con interpolación Hermite; d en muestras (>= 1).
	float read(float d) const {
		float maxD = (float) (mask - 3);
		d = std::min(std::max(d, 1.f), maxD);
		int di = (int) d;
		float f = d - di;
		int i = w - di;
		float y0 = buf[(i + 1) & mask], y1 = buf[i & mask];
		float y2 = buf[(i - 1) & mask], y3 = buf[(i - 2) & mask];
		float c1 = 0.5f * (y2 - y0);
		float c2 = y0 - 2.5f * y1 + 2.f * y2 - 0.5f * y3;
		float c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);
		return ((c3 * f + c2) * f + c1) * f + y1;
	}
	float tap(int d) const { return buf[(w - d) & mask]; }
};

// Allpass de Schroeder con retardo fijo.
struct Allpass {
	DelayLine d;
	int len = 1;
	void init(int l) { len = std::max(l, 1); d.init(len + 4); }
	void clear() { d.clear(); }
	float process(float x, float g) {
		float z = d.tap(len);
		float v = x + g * z;
		d.push(v);
		return z - g * v;
	}
};

struct OnePole {
	float z = 0.f;
	float lp(float x, float a) { z += a * (x - z); return z; }
};

inline float onePoleCoef(float fc, float sr) {
	fc = std::min(fc, 0.45f * sr);
	return 1.f - std::exp(-2.f * PI * fc / sr);
}

// Parámetros por canal (después de CV y SKEW), todos 0..1.
struct ChannelParams {
	float plexus = 0.3f, size = 0.5f, color = COLOR_NEUTRAL;
};

struct Params {
	ChannelParams ch[2];
	float decay = 0.5f;     // 0..1 (super-infinito por encima de 0.95)
	float diffuse = 0.3f;   // 0..1
	float couple = 0.3f;    // 0..1
};

struct Plexus {
	float sr = 48000.f;
	DelayLine line[2][NL];
	Allpass loopAp[2][NL];
	Allpass inAp[2][4];
	OnePole lpState[2][NL], hpState[2][NL];
	OnePole outSoft[2], outSharp[2];
	float sizeSm[2] = {0.1f, 0.1f};   // segundos, suavizado
	float plexSm[2] = {0.3f, 0.3f};
	float colorSm[2] = {COLOR_NEUTRAL, COLOR_NEUTRAL};
	// LFO en cuadratura (seno para L, coseno para R) que gira muestra a muestra
	float lfoS = 0.f, lfoC = 1.f, lfoRotC = 1.f, lfoRotS = 0.f;

	// Coeficientes de control: se recalculan cada CTL_BLOCK muestras, porque
	// exp/pow/log por muestra eran la mayor parte del consumo de CPU.
	int ctlCount = 0;
	float aSize = 0.f, aPar = 0.f, hpBase = 0.f, lpBase = 0.f, sharpA = 0.f;
	float sizeTarget[2] = {0.1f, 0.1f};
	float lpA[2] = {1.f, 1.f}, hpA[2] = {0.f, 0.f};
	float gLine[2][NL] = {};
	float gSuper = 1.f, cs = 1.f, sn = 0.f, soften = 1.f, sharp = 0.f;

	// Ratios de las líneas: reverb (no armónicos) y eco (múltiplos exactos).
	const float revRatio[NL] = {0.613f, 0.751f, 0.883f, 1.000f};
	const float echoRatio[NL] = {1.f, 2.f, 3.f, 4.f};
	const float apMs[NL] = {3.1f, 4.3f, 5.9f, 7.7f};
	const float inApMs[4] = {1.37f, 2.11f, 3.29f, 4.73f};
	const float outSign[NL] = {1.f, -1.f, 1.f, -1.f};

	void setSampleRate(float s) {
		sr = s;
		aSize = 1.f - std::exp(-1.f / (0.08f * sr));
		aPar = 1.f - std::exp(-1.f / (0.01f * sr));
		hpBase = onePoleCoef(15.f, sr);
		lpBase = onePoleCoef(16000.f, sr);
		sharpA = onePoleCoef(3000.f, sr);
		lfoRotC = std::cos(2.f * PI * 0.37f / sr);
		lfoRotS = std::sin(2.f * PI * 0.37f / sr);
		ctlCount = 0;
		int len = (int) (MAX_DELAY * sr) + 8;
		for (int c = 0; c < 2; c++) {
			for (int i = 0; i < NL; i++) {
				line[c][i].init(len);
				// L y R con longitudes de allpass ligeramente distintas
				loopAp[c][i].init((int) (apMs[i] * (c ? 1.07f : 1.f) * 0.001f * sr));
			}
			for (int i = 0; i < 4; i++)
				inAp[c][i].init((int) (inApMs[i] * (c ? 1.11f : 1.f) * 0.001f * sr));
		}
		clear();
	}

	void clear() {
		for (int c = 0; c < 2; c++) {
			for (int i = 0; i < NL; i++) {
				line[c][i].clear();
				loopAp[c][i].clear();
				lpState[c][i] = hpState[c][i] = OnePole();
			}
			for (int i = 0; i < 4; i++) inAp[c][i].clear();
			outSoft[c] = outSharp[c] = OnePole();
		}
		ctlCount = 0;
	}

	static float sizeSeconds(float s) {
		return VSIZE_MIN * std::pow(VSIZE_MAX / VSIZE_MIN, clamp01(s));
	}

	// Peso de cada ruta: PLEXUS alto va quitando rutas hasta dejar una sola.
	static float pathWeight(int i, float p) {
		if (i == 0) return 1.f;
		const float start[NL] = {0.f, 0.85f, 0.70f, 0.55f};
		return 1.f - smoothstep((p - start[i]) / 0.15f);
	}

	static float lineRatio(int i, float pe, const float* rev, const float* echo) {
		return lerp(rev[i], echo[i], pe);
	}
	static float echoAmount(float p) { return smoothstep(p * 1.25f - 0.1f); }   // 0 = reverb, 1 = eco

	// Recalcula los coeficientes caros (filtros, ganancias de realimentación,
	// couple, salida) a partir de los parámetros suavizados actuales.
	void updateControl(const Params& P) {
		for (int c = 0; c < 2; c++)
			sizeTarget[c] = sizeSeconds(P.ch[c].size);

		const float decay = clamp01(P.decay);
		const float diff = clamp01(P.diffuse);
		const float theta = clamp01(P.couple) * PI * 0.25f;
		cs = std::cos(theta); sn = std::sin(theta);

		// --- decay: RT60 en zona reverb, ganancia por repetición en zona eco
		float gEcho, rt;
		bool superInf = decay > 0.95f;
		if (!superInf) {
			float d = decay / 0.95f;
			gEcho = 0.985f * std::pow(d, 0.6f);
			rt = 0.15f * std::pow(150.f, d);   // 0.15 s .. 22 s
		} else {
			gEcho = 1.f; rt = 1e9f;
		}
		gSuper = superInf ? 1.f + (decay - 0.95f) / 0.05f * 0.06f : 1.f;
		const float logEcho = std::log(std::max(gEcho, 1e-6f));

		for (int c = 0; c < 2; c++) {
			// --- color: oscurece (LP) o aclara (HP)
			const float col = colorSm[c];
			lpA[c] = lpBase; hpA[c] = hpBase;
			if (col < COLOR_NEUTRAL) {
				float t = (COLOR_NEUTRAL - col) / COLOR_NEUTRAL;
				lpA[c] = onePoleCoef(16000.f * std::pow(450.f / 16000.f, t), sr);
			} else {
				float t = (col - COLOR_NEUTRAL) / (1.f - COLOR_NEUTRAL);
				// aclarar = los graves se apagan antes que los agudos (sin realzar nada,
				// para que la red nunca gane energía con DECAY por debajo del máximo)
				hpA[c] = onePoleCoef(15.f * std::pow(55.f, t), sr);    // 15 Hz .. 825 Hz
			}
			// --- ganancia de cada línea según su longitud (sin la modulación del LFO)
			const float pe = echoAmount(plexSm[c]);
			const float T = sizeSm[c] * sr;
			for (int i = 0; i < NL; i++) {
				float len = std::max(T * lineRatio(i, pe, revRatio, echoRatio) - loopAp[c][i].len, 2.f);
				// -3 * len / (rt * sr) en log10  ->  en log natural
				float logRev = superInf ? 0.f : std::max(-6.9077553f * len / (rt * sr), -13.815511f);
				gLine[c][i] = std::exp(lerp(logRev, logEcho, pe));
			}
		}
		// diffuse también suaviza la salida (de 18 kHz a 3 kHz)
		soften = onePoleCoef(18000.f * std::pow(3000.f / 18000.f, diff), sr);
		// con DIFFUSE bajo, "afila": realce de agudos fuera de la realimentación
		sharp = clamp01((0.4f - diff) / 0.4f);
	}

	// Entrada y salida en "unidades de red" (aprox. ±1 = ±5 V).
	void process(const float in[2], float out[2], const Params& P) {
		// --- suavizado de parámetros (SIZE lento para que suene a cinta)
		for (int c = 0; c < 2; c++) {
			plexSm[c] += aPar * (clamp01(P.ch[c].plexus) - plexSm[c]);
			colorSm[c] += aPar * (clamp01(P.ch[c].color) - colorSm[c]);
		}
		if (ctlCount-- <= 0) {
			ctlCount = CTL_BLOCK - 1;
			updateControl(P);
		}
		for (int c = 0; c < 2; c++)
			sizeSm[c] += aSize * (sizeTarget[c] - sizeSm[c]);

		// LFO lento para evitar resonancias metálicas en modo reverb
		{
			float s = lfoS * lfoRotC + lfoC * lfoRotS;
			float co = lfoC * lfoRotC - lfoS * lfoRotS;
			float k = 1.5f - 0.5f * (s * s + co * co);   // mantiene la amplitud en 1
			lfoS = s * k; lfoC = co * k;
		}

		const float diff = clamp01(P.diffuse);

		float y[2][NL], fb[2][NL], w[2][NL], len[2][NL], peCh[2];
		for (int c = 0; c < 2; c++) {
			const float p = plexSm[c];
			const float pe = echoAmount(p);
			peCh[c] = pe;
			const float T = sizeSm[c] * sr;
			const float apG = std::min(0.15f * (1.f - p) + 0.55f * diff, 0.75f);

			float lfo = c ? lfoC : lfoS;
			for (int i = 0; i < NL; i++) {
				float r = lineRatio(i, pe, revRatio, echoRatio);
				float mod = (1.f - pe) * 0.0025f * T * (i & 1 ? lfo : -lfo);
				// se descuenta el retardo del allpass interno para que SIZE sea exacto
				len[c][i] = std::max(T * r + mod - loopAp[c][i].len, 2.f);
				w[c][i] = pathWeight(i, p);

				float v = line[c][i].read(len[c][i]);
				v = loopAp[c][i].process(v, apG);
				// filtros de color
				v = lpState[c][i].lp(v, lpA[c]);
				float lowPart = hpState[c][i].lp(v, hpA[c]);
				v -= lowPart;
				y[c][i] = v;

				fb[c][i] = gLine[c][i] * gSuper * w[c][i];
			}
		}

		// --- matriz de enredo por canal: identidad (eco) .. Householder (reverb)
		float x[2][NL];
		for (int c = 0; c < 2; c++) {
			float e = clamp01(1.f - plexSm[c] * 1.4f);
			float s = 0.f;
			for (int i = 0; i < NL; i++) s += y[c][i] * w[c][i];
			for (int i = 0; i < NL; i++)
				x[c][i] = (y[c][i] - e * (2.f / NL) * s * w[c][i]) * fb[c][i];
		}
		// --- couple: rotación L/R de cada par de líneas (ortogonal, estable)
		for (int i = 0; i < NL; i++) {
			float l = x[0][i], r = x[1][i];
			x[0][i] = cs * l + sn * r;
			x[1][i] = -sn * l + cs * r;
		}

		// --- entrada: primeras reflexiones (diffuse) e inyección en la red
		for (int c = 0; c < 2; c++) {
			float v = in[c];
			float g = 0.7f * diff;
			float d = v;
			for (int k = 0; k < 4; k++) d = inAp[c][k].process(d, g);
			v = lerp(v, d, std::min(diff * 4.f, 1.f));   // con DIFFUSE a 0, entrada directa
			float wsum = 0.f;
			for (int i = 0; i < NL; i++) wsum += w[c][i];
			float inj = 1.f / std::sqrt(std::max(wsum, 1.f));
			float o = 0.f;
			for (int i = 0; i < NL; i++) {
				line[c][i].push(soft(x[c][i] + v * inj * w[c][i]));
				o += y[c][i] * lerp(outSign[i], 1.f, peCh[c]) * w[c][i];
			}
			o *= inj;
			o = outSoft[c].lp(o, soften);
			float low = outSharp[c].lp(o, sharpA);
			out[c] = o + 0.6f * sharp * (o - low);
		}
	}
};

// Seguidor de envolvente para CV OUT.
struct Envelope {
	float env = 0.f, lastSr = 0.f, atk = 0.f, rel = 0.f;
	float process(float x, float sr) {
		float a = std::fabs(x);
		if (sr != lastSr) {
			lastSr = sr;
			atk = 1.f - std::exp(-1.f / (0.004f * sr));
			rel = 1.f - std::exp(-1.f / (0.15f * sr));
		}
		env += (a > env ? atk : rel) * (a - env);
		return env;
	}
};

} // namespace vitra
} // namespace metcha
