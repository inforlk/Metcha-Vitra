// Medida de CPU del DSP de Vitra (más el trabajo por muestra del módulo).
// make bench  -> ns por muestra estéreo y % de una muestra a 48 kHz.
#include VITRA_HDR
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace metcha::vitra;

int main() {
	const float sr = 48000.f;
	const int N = (int) sr * 20;
	Plexus net;
	net.setSampleRate(sr);
	Envelope env;
	Params P;
	P.decay = 0.7f; P.diffuse = 0.5f; P.couple = 0.4f;
	P.ch[0].plexus = 0.25f; P.ch[1].plexus = 0.3f;
	P.ch[0].size = 0.6f; P.ch[1].size = 0.62f;
	P.ch[0].color = 0.4f; P.ch[1].color = 0.7f;
	unsigned seed = 1;
	double acc = 0.0;
	auto t0 = std::chrono::steady_clock::now();
	for (int n = 0; n < N; n++) {
		seed = seed * 1664525u + 1013904223u;
		float v = ((seed >> 9) * (1.f / 8388608.f) - 1.f) * 0.5f;
		float in[2] = {v, -v}, out[2];
		// knobs con movimiento lento para que nada se quede en caché
		P.ch[0].size = 0.6f + 0.1f * std::sin(n * 1e-5f);
		net.process(in, out, P);
		// trabajo del módulo por muestra (mezcla, saturación, envolvente)
		float mix = 0.5f;
		float dryG = std::cos(mix * PI * 0.5f), wetG = std::sin(mix * PI * 0.5f);
		float oL = 10.f * std::tanh((v * dryG + out[0] * wetG) / 2.f);
		float oR = 10.f * std::tanh((v * dryG + out[1] * wetG) / 2.f);
		acc += env.process(std::max(std::fabs(oL), std::fabs(oR)), sr);
	}
	auto t1 = std::chrono::steady_clock::now();
	double ns = std::chrono::duration<double, std::nano>(t1 - t0).count() / N;
	std::printf("%.1f ns/muestra  =  %.1f %% de una muestra a 48 kHz   (%g)\n", ns, ns / (1e9 / sr) * 100.0, acc);
	return 0;
}
