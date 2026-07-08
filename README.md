# ShrutiVibe++

JUCE/C++ VST3 synth for experimenting with Indian 22-shruti tuning, raga gestures, drone, and related microtonal systems.

**Copyright (c) 2026 Lawrence A. Frazier. All Rights Reserved.**

ShrutiVibe++ is an AI-assisted derivative work. See [COPYRIGHT.md](COPYRIGHT.md) for the full rights notice.

## What is implemented

- MIDI-driven JUCE synth plugin
- 22-shruti ratio mapping
- Additional tuning modes: 5-limit just intonation, 4-TET, 12-TET, 19-TET, 24-TET, and Pythagorean
- Selectable modeled starter sounds: sitar, bansuri, tanpura, santoor, shehnai, and sarod
- Glide time control for meend-style slides between notes
- Raga presets: Bhairav, Bhairavi, Todi, Kalyani/Yaman, and Darbari
- Mono legato mode for connected lead playing
- Reliable polyphonic MIDI by default, with channel-aware mono legato when enabled
- Gamaka depth/rate controls, with mod wheel increasing expression while you play
- Optional generated tanpura Sa-Pa-Sa drone
- Expanded drone controls: Sa-Pa-Sa, Sa-Ma-Sa, Sa-Ni-Sa, Sa-Pa-Ni patterns, motion, brightness, and level
- PC keyboard performance toggle for QWERTY/numeric keypad note entry
- Simple harmonic starter voice with ADSR
- Liquid glass GUI controls for instrument, raga, tuning system, base frequency, glide, gamaka, drone, PC keyboard, and output level
- VST3 and standalone targets

## Configure

This project defaults to `C:/JUCE-master`.

```powershell
cmake -S . -B build -DJUCE_DIR=C:/JUCE-master
```

## Build

```powershell
cmake --build build --config Release
```

## PC Keyboard Mode

Turn on `PC keyboard` in the plugin GUI and click the plugin panel so it has keyboard focus.

Chromatic row:

```text
A W S E D F T G Y H U J K
```

Numeric keypad major notes:

```text
Num 1 2 3 4 5 6 7 8
```

The VST3 artefact is usually created under:

```text
build/IndianShrutiPlugin_artefacts/Release/VST3/
```

The project is configured to leave the VST3 in the build folder so the build does not need administrator rights.
After building, copy the resulting `.vst3` folder manually into your preferred VST3 folder, such as:

```text
C:\Program Files\Common Files\VST3
```

## Next musical steps

- Add SFZ or WAV sample playback for sitar, bansuri, tanpura, tabla, and related instruments
- Add root-note selection
- Add MPE per-note expression
