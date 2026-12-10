# Metcha Vitra: User Manual

*Español: [MANUAL.es.md](MANUAL.es.md)*

![Metcha Vitra panel](../res/preview.png)

## Contents

1. [Overview](#1-overview)
2. [Installing](#2-installing)
3. [Panel layout](#3-panel-layout)
4. [Inputs, outputs, LEVEL and MIX](#4-inputs-outputs-level-and-mix)
5. [The Plexus network](#5-the-plexus-network)
6. [SKEW](#6-skew)
7. [SEND and CV OUT](#7-send-and-cv-out)
8. [Lights](#8-lights)
9. [CV inputs](#9-cv-inputs)
10. [Patch ideas](#10-patch-ideas)
11. [Technical reference](#11-technical-reference)
12. [Troubleshooting](#12-troubleshooting)

---

## 1. Overview

Metcha Vitra is a **stereo spatial texturizer** for VCV Rack 2. It moves
continuously from a dense reverb to a multi-tap echo and on to a clean echo,
with no modes or switches: the full range of every control is always
available.

Inside is a **"Plexus" network** of feedback delay lines (four per side). The
controls decide how many paths there are and how much they mix with each
other (PLEXUS), the time between them (SIZE), how long the sound lasts inside
(DECAY), how soft it gets (DIFFUSE), how its timbre changes over time (COLOR)
and how much the left and right sides mix (COUPLE).

- 16 HP, brand **Metcha**.
- Stereo, with mono normalizations on the L input and output.
- Eight CV inputs, four of them with attenuverters.
- SEND gate to "inject" sound into the network only when you want.
- CV OUT envelope follower.
- Monophonic (one voice per cable).

## 2. Installing

1. Go to the [Releases page](https://github.com/inforlk/Metcha-Vitra/releases/latest)
   and download the `.vcvplugin` for your system:
   - `win-x64`: Windows
   - `lin-x64`: Linux
   - `mac-x64`: macOS on Intel
   - `mac-arm64`: macOS on Apple Silicon (M1, M2, M3…)
2. In Rack, open *Help → Open user folder*.
3. Copy the `.vcvplugin` into the `plugins-<os>-<cpu>` folder
   (for example `plugins-win-x64`).
4. Restart Rack. The module shows up in the browser as **Metcha Vitra**,
   brand **Metcha**.

To update, copy the new `.vcvplugin` into the same folder and restart Rack.

## 3. Panel layout

| Area | What is there |
|---|---|
| **Top left** | L[M] and R inputs, and the LEVEL knob. |
| **Top center** | MIX knob (dry / wet) and the Size window (four light bars). |
| **Top right** | L[M] and R outputs, and below them the MIX CV input (white box). |
| **Center** | The big SIZE knob with its attenuverter (⊖ ⊕) and CV input. DIFFUSE with its CV on the right and COUPLE with its CV on the left. |
| **Knob row** | PLEXUS, DECAY and COLOR, each with its attenuverter below. |
| **Bottom row** | CV inputs for PLEXUS, DCY (DECAY) and COLOR, the CV OUT output, the SEND input, the SKEW pad and the two lights. |

The **white boxes** mark the CV inputs. The small arrows next to SIZE, PLEXUS
and COLOR are a reminder that these are the three parameters SKEW acts on.

## 4. Inputs, outputs, LEVEL and MIX

| Control | Description |
|---|---|
| **IN L[M]** | Left input. If **R** is unpatched, L feeds both sides (mono input). |
| **IN R** | Right input. |
| **OUT L[M]** | Left output. If **OUT R** is unpatched, OUT L gives the **mono sum** of both sides. |
| **OUT R** | Right output. |
| **LEVEL** | Input gain. **Unity gain is at 2:30** (75 %). Beyond it, it boosts up to +5 dB and clips softly, useful for quiet signals or deliberate grit. For most signals start between 12:00 and 1:00. |
| **MIX** | Blend between the dry signal and the Plexus network, equal power. Fully left: dry only. Fully right: effect only. |

So you can work mono → mono, mono → stereo, stereo → mono or stereo → stereo.
The outputs are softly limited to ±10 V.

## 5. The Plexus network

### 5.1 PLEXUS

The main control. It sets **how many feedback paths** there are and **how
entangled** they are:

| Position | Behavior |
|---|---|
| Fully left | Four paths per side with non-harmonic times, fully mixed with each other: **dense reverb**. |
| Center | The paths mix less and their times move toward multiples of SIZE: reverb with distinct echoes. |
| 2:00 to 4:00 | The paths are nearly independent and gradually disappear: **multi-tap echo** with repeats at 1×, 2×, 3× and 4× SIZE. |
| Fully right | **A single path** is left: a clean echo repeating every SIZE. |

The change is continuous, so modulating PLEXUS with CV moves the space from
reverb to echo without jumps.

### 5.2 SIZE

Sets the **time between paths**, from **3 ms to 1 s** (exponential; about
55 ms at center).

- With low PLEXUS it works as **room size**.
- With high PLEXUS it is the echo **repeat time**.

SIZE is continuous and slightly smoothed, so turning it **bends the pitch** of
what is already inside, like changing tape speed. The attenuverter (⊖ ⊕)
scales the SIZE CV input.

### 5.3 DECAY

How long the **sound circulates** inside the network.

- With low PLEXUS it is a reverb time (RT60) of about **0.15 s to 22 s**.
- With high PLEXUS it is the feedback amount per repeat, up to almost 100 %.
- Over the last 5 % of its travel (the arrow toward **∞**) it is
  **super-infinite**: the network sustains itself and even grows a little,
  up to its internal saturator. The sound does not fade while DECAY stays there.

### 5.4 DIFFUSE

Combines **early reflections and filtering**. It softens or sharpens the result:

- **Below 11:00**: **sharpens**. Near zero the input goes straight into the network,
  and the output gets a high-frequency lift (stronger further left), so attacks
  and repeats sound defined.
- **Turning up**: allpass diffusers smear the attacks, another diffuser inside
  the feedback makes each repeat softer than the last, and the output darkens
  a little (from 18 kHz to 3 kHz at maximum).

### 5.5 COLOR

A filter network **inside the feedback**, so its effect builds up with every
pass: the sound changes timbre **over time**.

- **At 1:00**: neutral.
- **Left of 1:00**: darkens. Each pass loses highs (low-pass from 16 kHz down to 450 Hz).
- **Right of 1:00**: brightens. Each pass loses lows (high-pass from 15 Hz up to
  825 Hz), so the tail is left with the highs.

COLOR never boosts anything inside the feedback, so with DECAY below the
super-infinite zone the tail always fades out.

### 5.6 COUPLE

Controls the **stereo image**: how isolated or intermingled the left and
right sides are inside the network.

- **Fully left**: **dual mono**. What goes in on L stays on L.
- **Turning right**: the L and R paths interlace more and more and the sound
  travels from side to side.

## 6. SKEW

SKEW spreads the values of **PLEXUS, SIZE and COLOR** between the left and
right sides, to widen or destabilize the stereo image.

**Setting the amount.** Hold the SKEW pad and **turn PLEXUS, SIZE or COLOR**.
While you hold it, turning changes that parameter's skew amount (up to ±50 %)
instead of the knob. When you let go of the pad, the knob returns to where it
was.

**Modes** (light next to the pad):

| Light | Mode | Effect |
|---|---|---|
| Off | No skew | L and R use the same values. |
| **Yellow** | Inverse | L subtracts the skew and R adds it: the sides move apart. |
| **Green** | Tandem | The amount is kept, but both sides move in the same direction. |

- A **short tap** switches between yellow and green.
- Setting an amount while the light is off turns it yellow.
- **Holding 1 s without turning anything** clears the skew and turns the light off.

The skew amounts and mode are saved with the patch.

## 7. SEND and CV OUT

### SEND

Gate input that decides **whether the input enters the Plexus network**.

- Unpatched, it is **normalled high**: the input always goes in.
- High gate (1 V or more): the input enters the network.
- Low gate: nothing new goes in, but the tail keeps sounding.
- It does not change the dry / wet mix: the dry signal still passes according to MIX.
- Transitions use a 2 ms ramp to avoid clicks.

Use it for dub techniques, to give the space a rhythm with a gate sequence or
a clock division, and to "freeze" a texture with DECAY at super-infinite.

### CV OUT

**Envelope follower** of the outputs: a 0 to 10 V voltage that tracks Vitra's
current level (about 4 ms attack, 150 ms release). Patch it to other modules,
or back into Vitra's own inputs so the space reacts to itself. The red light
next to CV OUT shows it.

## 8. Lights

| Light | What it shows |
|---|---|
| **Size window** (4 bars) | How many bars are lit, from the bottom up, shows SIZE (average of L and R). The color goes from cyan (small room) through green and amber to red (long echo). Brightness follows the output activity. |
| **Red** (next to CV OUT) | CV OUT level. |
| **Yellow / green** (next to SKEW) | Skew mode: yellow = inverse, green = tandem, off = no skew. |

## 9. CV inputs

| Input | Scaling |
|---|---|
| **MIX**, **DIFFUSE**, **COUPLE** | Added to the knob: 1 V = 10 % of the travel (±10 V covers all of it). |
| **SIZE**, **PLEXUS**, **DCY** (DECAY), **COLOR** | Go through their attenuverter (⊖ ⊕). With the attenuverter at maximum, ±5 V covers the whole range; at center it does nothing; to the left it inverts the CV. |
| **SEND** | Gate: high from 1 V. |

Knob + CV is always clamped to the control's range.

## 10. Patch ideas

- **Plate-ish reverb:** PLEXUS low, SIZE around 11:00, DECAY at 1:00, DIFFUSE at 2:00 and COLOR slightly left of 1:00.
- **Rhythmic multi-tap echo:** PLEXUS around 3:00, SIZE to taste and DIFFUSE at zero. Sequence SEND with a clock division to send only some notes.
- **Dub echo:** PLEXUS fully right (single echo), DECAY high and a gate sequence into SEND. Move SIZE by hand for tape-style pitch bends.
- **Frozen pad:** DECAY at maximum (super-infinite), then take SEND low to hold the texture while you play on top with the dry signal.
- **Wide stereo from mono:** patch only IN L, set COUPLE around 12:00 and add an inverse (yellow) skew on SIZE.
- **Self-modulation:** CV OUT → PLEXUS or COLOR CV, with the attenuverter slightly negative, so the space reacts to its own level.

### Example patch

[`patches/Vitra Basic.vcv`](https://github.com/inforlk/Metcha-Vitra/raw/main/patches/Vitra%20Basic.vcv) uses only
Fundamental modules plus Metcha Vitra: SEQ 3 → VCO (saw) → VCF → VCA (short
ADSR envelope) → Metcha Vitra → Audio, in stereo. Open it with
**File > Open** and pick your audio device in the AUDIO module.

### Audio examples

The [`demos/`](../demos) folder has seven WAV examples rendered with Vitra's DSP (room, dark and bright reverb, multi-tap echo, dub echo, stereo skew and super-infinite). The README lists the settings of each one.

## 11. Technical reference

| Parameter | Value |
|---|---|
| Width | 16 HP |
| Delay lines | 4 per side (8 total), Hermite interpolation |
| SIZE | 3 ms – 1 s, exponential, about 80 ms smoothing |
| Path ratios | Reverb: 0.61 / 0.75 / 0.88 / 1.0 × SIZE. Echo: 1 / 2 / 3 / 4 × SIZE |
| Paths dropping out | 4th between 55 % and 70 % PLEXUS, 3rd between 70 % and 85 %, 2nd between 85 % and 100 % |
| Path mixing | Full Householder at PLEXUS 0, none from 71 % up |
| DECAY | RT60 from 0.15 s to 22 s (reverb), feedback up to 0.985 (echo), super-infinite above 95 % |
| COLOR | Neutral at 58.3 % (1:00). Low-pass from 16 kHz to 450 Hz, or high-pass from 15 Hz to 825 Hz. No boosts inside the feedback |
| DIFFUSE | 4 input allpasses (1.4–4.7 ms), 1 allpass per path, output low-pass from 18 kHz to 3 kHz, output high lift (up to +4 dB above 3 kHz) below 40 % |
| COUPLE | Rotation between the L and R paths from 0° to 45° |
| LEVEL | Gain = (knob / 0.75)², unity at 75 %, max ×1.78 (+5 dB), soft clipping |
| Outputs | ±10 V with soft limiting |
| CV OUT | 0–10 V, 4 ms attack, 150 ms release |
| Max delay per line | 5 s |

Every line has a soft saturator, so no combination of settings can make the
network blow up: the `make test` suite checks this over 216 extreme
combinations, and also checks that the tail never grows with DECAY below
95 %. `make demo` renders WAV examples of each zone (reverb, echo, skew,
super-infinite).

## 12. Troubleshooting

| Problem | What to do |
|---|---|
| No effect | Check that MIX is not fully left and that SEND does not have a low gate patched. |
| The tail never ends | DECAY is in the super-infinite zone (the last 5 %). Turn it down a little. |
| It sounds metallic | Raise DIFFUSE or lower PLEXUS a bit. Very short SIZE with high PLEXUS gives comb-like resonances, which is expected. |
| Moving SIZE changes the pitch | That is normal: SIZE stretches the time of what is already in the network, like tape. |
| Sound only on one side | With COUPLE at zero and only IN R patched, the left side gets nothing. Use IN L[M] for mono, or raise COUPLE. |
| The output is mono | If OUT R is unpatched, OUT L gives the mono sum. Patch both outputs. |
| The knob jumps back when releasing SKEW | Expected: while you hold SKEW, the knob only sets the skew amount. |
| The module is not in the browser | Check that the `.vcvplugin` matches your system, that it is in the `plugins-<os>-<cpu>` folder, and restart Rack. |
