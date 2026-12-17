# Metcha Vitra: Module for VCV Rack 2

A stereo spatial texturizer that morphs continuously between dense reverb and
multi-tap echo, with no modes to switch. Inside is a "Plexus" of feedback
delay lines: PLEXUS sets how many paths there are and how entangled they are,
SIZE sets the time between them, and DECAY, DIFFUSE, COLOR and COUPLE shape
how the sound lives and changes inside the network. 16 HP, brand *Metcha*.
Name, panel and code are original.

![Panel](res/preview.png)

📖 **Full manual:** [English](docs/MANUAL.md) · [Español](docs/MANUAL.es.md) · 🔊 [Audio examples](#audio-examples)

## Controls

**Audio**

| Control | What it does |
|---|---|
| IN L[M] / R | Stereo input. With R unpatched, L feeds both sides (mono in). |
| OUT L[M] / R | Stereo output. With R unpatched, L gives the mono sum. |
| LEVEL | Input gain: unity at 2:30 (75 %), up to +5 dB beyond it with soft clipping. Start at 12:00 to 1:00. |
| MIX (+ CV) | Dry / wet blend, equal power. |

**Plexus network**

| Control | What it does |
|---|---|
| PLEXUS (+ attenuverter, CV) | Number of feedback paths and how entangled they are. Low: many entangled paths, a dense reverb. High: fewer independent paths, multi-tap echo, and a single clean echo at maximum. |
| SIZE (+ attenuverter, CV) | Time between the paths, 3 ms to 1 s. Room size with low PLEXUS, echo time with high PLEXUS. Continuous: moving it bends the pitch like tape. |
| DECAY (+ attenuverter, CV) | How long the sound circulates. Over the last 5 % it becomes **super-infinite**: the network sustains and grows into its soft saturator. |
| DIFFUSE (+ CV) | Early reflections and filtering: from sharp (high lift, clean taps) to soft, smeared ones. |
| COLOR (+ attenuverter, CV) | Filter network inside the feedback. Left of 1:00 it darkens over time (highs fade first), right of 1:00 it brightens (lows fade first). Neutral at 1:00. |
| COUPLE (+ CV) | Stereo image: fully left is dual mono (L and R isolated); turning right interlaces the two sides. |

**Skew, send and CV out**

| Control | What it does |
|---|---|
| SKEW (pad + light) | Spreads PLEXUS, SIZE and COLOR between L and R. **Hold the pad and turn** PLEXUS, SIZE or COLOR to set each skew amount (the knob springs back on release). **Tap**: yellow (L and R move in opposite directions) ↔ green (same direction). **Hold 1 s** without turning: clear, light off. |
| SEND | Gate input, normalled high. Low: the input stops entering the network (the tail keeps sounding). It does not change the dry signal. |
| CV OUT | Envelope follower of the outputs, 0 to 10 V. The red light shows it. |
| Size window | Four bars: how many are lit and their color (cyan → green → amber → red) show SIZE; brightness follows the output activity. |

## Audio examples

Rendered with Vitra's own DSP (`make demo`): a plucked saw melody for 4 seconds, then the tail. 10 s each, 48 kHz stereo WAV. These are recordings of this plugin, not of any hardware.

| File | Settings |
|---|---|
| [1-room-reverb.wav](demos/1-room-reverb.wav) | Plexus 10 %, Size 55 %, Decay 55 %, Diffuse 50 %, Color 1:00, Couple 40 % |
| [2-dark-long-reverb.wav](demos/2-dark-long-reverb.wav) | Plexus 5 %, Size 75 %, Decay 85 %, Diffuse 70 %, Color 25 % (dark), Couple 60 % |
| [3-bright-reverb.wav](demos/3-bright-reverb.wav) | Plexus 15 %, Size 60 %, Decay 80 %, Diffuse 40 %, Color 90 % (bright), Couple 50 % |
| [4-multi-tap-echo.wav](demos/4-multi-tap-echo.wav) | Plexus 80 %, Size 68 %, Decay 55 %, Diffuse 0 %, Color 1:00, Couple 20 % |
| [5-dub-echo.wav](demos/5-dub-echo.wav) | Plexus 100 % (single echo), Size 80 %, Decay 80 %, Color 40 %, Couple 0 %; SEND closes at 2 s |
| [6-stereo-skew.wav](demos/6-stereo-skew.wav) | Plexus 45 %, Size 65 % with inverse Skew ±12 % on Size, Decay 65 %, Couple 0 % |
| [7-super-infinite.wav](demos/7-super-infinite.wav) | Plexus 20 %, Size 70 %, Decay 100 % (super-infinite), Diffuse 60 %; SEND closes at 2 s and the texture holds |

## Installing

1. Download the `.vcvplugin` for your system (Windows, Linux, or macOS Intel / Apple Silicon) from the [latest release](https://github.com/inforlk/Metcha-Vitra/releases/latest).
2. Copy it into the `plugins-<os>-<cpu>` folder of your Rack user folder (in Rack: *Help → Open user folder*).
3. Restart Rack. The module shows up in the browser as **Metcha Vitra** (brand *Metcha*).

## Building from source

1. Set up the build tools for your OS as described in the
   [VCV Rack plugin development guide](https://vcvrack.com/manual/Building#Building-Rack-plugins)
   (MSYS2 MINGW64 on Windows, Xcode command line tools on macOS, build-essential on Linux),
   and download the Rack SDK for your platform.
2. In the plugin folder:
   ```
   export RACK_DIR=/path/to/Rack-SDK
   make            # build the plugin
   make dist       # create dist/MetchaVitra-<version>-<os>-<cpu>.vcvplugin
   make install    # copy it to your Rack plugins folder
   ```
3. DSP tests without opening Rack: `make test` (echo timing, reverb density, decay, super-infinite stability, no tail growth below max decay, color, couple, and 216 parameter combinations).
4. Audio examples without Rack: `make demo` writes WAV files of each zone to `demos/`.
5. CPU benchmark with Rack's compiler flags: `make bench` prints the cost per stereo sample and the share of a 48 kHz sample period.

GitHub Actions (`.github/workflows/build-plugin.yml`) runs engine tests and builds all platforms on pushes to `main` and pull requests without changing any published release. For a test build, open **Actions → Build VCV Rack Plugin → Run workflow** and select `windows` (default) or `all`; the `.vcvplugin` files are available as workflow artifacts.

To publish an approved new version, update `plugin.json`, commit it to `main`, and push a new tag `v<plugin.json version>`. The workflow runs the tests, verifies all four packages, generates release notes from the commit history and publishes a new release. Existing releases are never overwritten.

## Files

| File | Contents |
|---|---|
| `src/VitraDSP.hpp` | DSP core: Plexus network, delay lines, filters, envelope follower. No Rack dependencies. |
| `src/MetchaVitra.cpp` | Module: parameters, CV, skew logic, send gate, mix, lights and widgets. |
| `src/VitraLayout.hpp` | Component positions (generated). |
| `res/MetchaVitra.svg` | Panel (text drawn as strokes). |
| `res/components/*.svg` | White knobs and the SKEW pad. |
| `tools/make_vitra_panel.py` | Generates the panel, the components and `VitraLayout.hpp` from a single table: `python3 tools/make_vitra_panel.py` (`--preview file.svg` also draws knobs and jacks). |
| `tests/test_vitra.cpp` | DSP tests. |
| `tests/render_demo.cpp` | Renders the WAV examples (`make demo`). |
| `tests/bench_vitra.cpp` | CPU benchmark (`make bench`). |
| `demos/*.wav` | Audio examples. |

## Patch ideas

* **Plate-ish reverb:** PLEXUS low, SIZE around 11:00, DECAY 1:00, DIFFUSE 2:00, COLOR slightly left of 1:00.
* **Rhythmic multi-tap echo:** PLEXUS around 3:00, SIZE to taste, DIFFUSE at zero; sequence SEND with a clock division to inject only some notes.
* **Dub echo:** PLEXUS full right (single echo), DECAY high, a gate sequence into SEND, and modulate SIZE by hand for tape-like pitch bends.
* **Frozen pad:** DECAY at maximum (super-infinite), then drop SEND low to hold the texture while you play on top with the dry signal.
* **Wide stereo from mono:** patch only IN L, set COUPLE around 12:00, and add an inverse (yellow) SKEW on SIZE.
* **Self-modulation:** CV OUT → PLEXUS or COLOR CV with the attenuverter slightly negative, so the space reacts to how loud it is.

### Example patch

[`patches/Vitra Basic.vcv`](https://github.com/inforlk/Metcha-Vitra/raw/main/patches/Vitra%20Basic.vcv) (click to download it, then open it with **File > Open**) uses only Fundamental modules plus Metcha Vitra: SEQ 3 → VCO (saw) → VCF → VCA (ADSR pluck) → Metcha Vitra → Audio, in stereo. Pick your own audio device in the AUDIO module.

## License

Copyright © 2026 Pablo. Licensed under the GNU General Public License v3.0 or later; see [LICENSE](LICENSE).
