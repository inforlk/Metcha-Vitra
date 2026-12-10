# Metcha Vitra

Stereo spatial texturizer for VCV Rack 2 (16 HP, brand Metcha). It morphs continuously between dense reverb and multi-tap echo.

![Metcha Vitra](res/preview.png)

## Controls

| Control | What it does |
|---|---|
| **IN L[M] / R** | Stereo input; L feeds both sides when R is unpatched |
| **OUT L[M] / R** | Stereo output; L gives the mono sum when R is unpatched |
| **LEVEL** | Input level (unity at 2:30, more = boost / soft clipping) |
| **MIX** + CV | Dry / wet |
| **SIZE** + attenuverter + CV | Room size with low Plexus, echo time with high Plexus (3 ms – 1 s) |
| **PLEXUS** + attenuverter + CV | Number of feedback paths and how entangled they are: reverb ↔ multi-tap echo ↔ single echo |
| **DECAY** + attenuverter + CV | Feedback; super-infinite at max |
| **DIFFUSE** + CV | Early reflections + filtering: sharp ↔ soft |
| **COLOR** + attenuverter + CV | Darkens left of 1:00, brightens right of 1:00 (over time) |
| **COUPLE** + CV | Dual mono ↔ fully interlaced L/R |
| **SEND** | Gate (normalled high): low = input does not enter the network |
| **CV OUT** | Envelope follower of the outputs (red LED) |
| **SKEW** | Hold + turn Plexus / Size / Color to set L/R offsets. Tap: yellow (inverse) ↔ green (tandem). Hold 1 s: clear |
| **Size window** | Bars show Size (cyan → green → amber → red) and light with the output activity |

## Build

```
make RACK_DIR=<Rack SDK> dist     # plugin
make test                         # DSP tests, no Rack needed
python3 tools/make_vitra_panel.py # regenerates panel, components and src/VitraLayout.hpp
```

Every push to `main` builds Windows, Linux and macOS (Intel and Apple Silicon) and publishes the release `v<plugin.json version>`.

License: GPL-3.0-or-later.
