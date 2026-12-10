// Renderiza ejemplos de audio (WAV estéreo, 48 kHz) con el DSP de Vitra para
// escuchar cada zona sin abrir Rack, y mide nivel seco / húmedo.
// Uso: make demo  -> demos/*.wav
#include "../src/VitraDSP.hpp"
#include <cstdio>
#include <cstdint>
#include <cmath>
#include <string>
#include <vector>
using namespace metcha::vitra;

static const float SR = 48000.f;

struct Preset {
	const char* name;
	float plexus, size, decay, diffuse, color, couple, mix;
	float skewSize;      // skew inverso en SIZE (0 = sin skew)
	bool sendGated;      // SEND solo en la primera mitad
};

// Fuente: pluck de sierra filtrada, notas de una escala menor, 2 por segundo.
static void source(int n, float& l, float& r) {
	static const int notes[8] = {0, 3, 7, 10, 12, 7, 3, 5};
	int step = n / (int) (SR * 0.5f);
	float t = (n % (int) (SR * 0.5f)) / SR;
	float f = 110.f * std::pow(2.f, notes[step % 8] / 12.f);
	float ph = std::fmod(f * (n / SR), 1.f);
	float saw = 2.f * ph - 1.f;
	float env = std::exp(-t * 9.f);
	static float lp = 0.f;
	float a = 1.f - std::exp(-2.f * PI * (300.f + 4000.f * env) / SR);
	lp += a * (saw - lp);
	l = r = lp * env * 5.f;   // ±5 V como en Rack
}

static void writeWav(const std::string& path, const std::vector<float>& L, const std::vector<float>& R) {
	FILE* f = fopen(path.c_str(), "wb");
	if (!f) { printf("no se pudo escribir %s\n", path.c_str()); return; }
	uint32_t n = L.size(), bytes = n * 4;
	auto w32 = [&](uint32_t v) { fwrite(&v, 4, 1, f); };
	auto w16 = [&](uint16_t v) { fwrite(&v, 2, 1, f); };
	fwrite("RIFF", 1, 4, f); w32(36 + bytes); fwrite("WAVEfmt ", 1, 8, f);
	w32(16); w16(1); w16(2); w32((uint32_t) SR); w32((uint32_t) SR * 4); w16(4); w16(16);
	fwrite("data", 1, 4, f); w32(bytes);
	for (uint32_t i = 0; i < n; i++) {
		int16_t a = (int16_t) std::lrint(std::max(-1.f, std::min(1.f, L[i] / 10.f)) * 32767.f);
		int16_t b = (int16_t) std::lrint(std::max(-1.f, std::min(1.f, R[i] / 10.f)) * 32767.f);
		fwrite(&a, 2, 1, f); fwrite(&b, 2, 1, f);
	}
	fclose(f);
}

int main(int argc, char** argv) {
	std::string dir = argc > 1 ? argv[1] : "demos";
	const Preset presets[] = {
		{"1-reverb-sala",        0.10f, 0.55f, 0.55f, 0.50f, COLOR_NEUTRAL, 0.40f, 0.45f, 0.f, false},
		{"2-reverb-oscura-larga",0.05f, 0.75f, 0.85f, 0.70f, 0.25f,         0.60f, 0.55f, 0.f, false},
		{"3-reverb-brillante",   0.15f, 0.60f, 0.80f, 0.40f, 0.90f,         0.50f, 0.50f, 0.f, false},
		{"4-eco-multitap",       0.80f, 0.68f, 0.55f, 0.00f, COLOR_NEUTRAL, 0.20f, 0.45f, 0.f, false},
		{"5-eco-simple-dub",     1.00f, 0.80f, 0.80f, 0.15f, 0.40f,         0.00f, 0.45f, 0.f, true},
		{"6-skew-estereo",       0.45f, 0.65f, 0.65f, 0.30f, COLOR_NEUTRAL, 0.00f, 0.50f, 0.12f, false},
		{"7-super-infinito",     0.20f, 0.70f, 1.00f, 0.60f, 0.45f,         0.50f, 0.60f, 0.f, true},
	};
	const int n = (int) (SR * 10.f);
	for (const Preset& p : presets) {
		Plexus net;
		net.setSampleRate(SR);
		Params P;
		for (int c = 0; c < 2; c++) {
			float s = (c == 0 ? -1.f : 1.f) * p.skewSize;
			P.ch[c].plexus = p.plexus; P.ch[c].size = clamp01(p.size + s); P.ch[c].color = p.color;
		}
		P.decay = p.decay; P.diffuse = p.diffuse; P.couple = p.couple;
		std::vector<float> L(n), R(n);
		double dryE = 0, wetE = 0;
		for (int i = 0; i < n; i++) {
			float l, r;
			if (i < (int) (SR * 4.f)) source(i, l, r); else l = r = 0.f;
			float in[2] = {soft(l / 5.f), soft(r / 5.f)};
			float send = (!p.sendGated || i < (int) (SR * 2.f)) ? 1.f : 0.f;
			float x[2] = {in[0] * send, in[1] * send};
			float wet[2];
			net.process(x, wet, P);
			float dg = std::cos(p.mix * PI * 0.5f), wg = std::sin(p.mix * PI * 0.5f);
			L[i] = 10.f * std::tanh(5.f * (in[0] * dg + wet[0] * wg * WET_GAIN) / 10.f);
			R[i] = 10.f * std::tanh(5.f * (in[1] * dg + wet[1] * wg * WET_GAIN) / 10.f);
			if (i < (int) (SR * 4.f)) { dryE += in[0] * in[0]; wetE += wet[0] * wet[0] * WET_GAIN * WET_GAIN; }
		}
		float ratio = 10.f * std::log10((float) (wetE / std::max(dryE, 1e-12)));
		printf("%-24s húmedo vs seco: %+5.1f dB\n", p.name, ratio);
		writeWav(dir + "/" + p.name + ".wav", L, R);
	}
	return 0;
}
