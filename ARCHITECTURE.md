# NOCTRA — Technical Architecture

## 1. General Architecture

```
FL Studio / DAW Host
        │
        ▼
  NoctraProcessor (VST3 AudioProcessor)
        │
        ├── AudioProcessorValueTreeState  ← automation, presets
        ├── MidiEngine                    ← MIDI routing, MPE
        ├── AudioEngine                   ← DSP orchestrator
        │       ├── SynthEngine           ← polyphonic synth
        │       ├── SamplerEngine         ← multi-sample player
        │       ├── DrumEngine            ← step sequencer + drum voices
        │       ├── MixerEngine           ← per-channel DSP + master bus
        │       └── FXChain               ← insert + send effects
        ├── BeatDNAEngine                 ← creative parameter space
        ├── SongBuilder                   ← arrangement / section management
        ├── SoundLibrary                  ← preset + sample database
        ├── StateManager                  ← project save/load (ValueTree)
        └── EventBus                      ← decoupled inter-module messages
                │
        NoctraEditor (AudioProcessorEditor)
                │
        MainComponent
                ├── TopBar               (BPM, Key, Preset, CPU)
                ├── NavSidebar           (page navigation icons)
                ├── <ActivePanel>        (swapped on nav click)
                │       HomePanel / SynthPanel / DrumsPanel / …
                ├── SoundBrowser         (always-visible right panel)
                └── TransportBar         (play/stop/rec/timeline)
```

## 2. Folder Structure

```
NOCTRA/
├── CMakeLists.txt
├── ARCHITECTURE.md
├── BUILD.md
├── Source/
│   ├── Core/
│   │   ├── NoctraProcessor.h/cpp    VST3 AudioProcessor root
│   │   ├── NoctraEditor.h/cpp       AudioProcessorEditor root
│   │   ├── AudioEngine.h/cpp        DSP sub-engine orchestrator
│   │   ├── EventBus.h/cpp           Observer bus (non-audio thread)
│   │   ├── StateManager.h/cpp       ValueTree project serialization
│   │   ├── MidiEngine.h/cpp         MIDI input routing + voice allocation
│   │   └── ParameterIDs.h           All APVTS parameter ID strings
│   ├── Synth/
│   │   ├── SynthEngine.h/cpp        Polyphonic synth orchestrator
│   │   ├── Voice.h/cpp              Single polyphonic voice
│   │   ├── Oscillator.h/cpp         Multi-waveform oscillator DSP
│   │   ├── Filter.h/cpp             Ladder + state-variable filter
│   │   ├── Envelope.h/cpp           ADSR with optional curve shaping
│   │   ├── LFO.h/cpp                Tempo-sync LFO
│   │   └── ModMatrix.h/cpp          N-source → M-destination modulation
│   ├── Sampler/
│   │   ├── SamplerEngine.h/cpp      Multi-zone sample player
│   │   ├── SamplePlayer.h/cpp       Per-voice sample streaming
│   │   └── SampleLoader.h/cpp       WAV/AIFF/FLAC loading + caching
│   ├── Drums/
│   │   ├── DrumEngine.h/cpp         Drum machine + transport sync
│   │   ├── DrumTrack.h/cpp          Single drum channel (steps + voice)
│   │   ├── StepSequencer.h/cpp      Step grid state + playback engine
│   │   └── GrooveLab.h/cpp          Swing, humanize, velocity patterns
│   ├── BeatDNA/
│   │   ├── BeatDNAEngine.h/cpp      Creative parameter space → module influence
│   │   └── StylePresets.h/cpp       Genre presets (Dark Reggaeton etc.)
│   ├── SongBuilder/
│   │   ├── SongBuilder.h/cpp        Section arrangement + automation
│   │   └── Arrangement.h/cpp        Song sections data model
│   ├── FX/
│   │   ├── FXChain.h/cpp            Insert chain manager
│   │   ├── ReverbFX.h/cpp           Algorithmic reverb
│   │   ├── DelayFX.h/cpp            Stereo / ping-pong delay
│   │   └── ChorusFX.h/cpp           Chorus + flanger + phaser
│   ├── Mixer/
│   │   ├── MixerEngine.h/cpp        Channel routing + summing
│   │   ├── MixerChannel.h/cpp       Volume / pan / mute / solo / inserts
│   │   └── MasterBus.h/cpp          Master EQ + limiter + metering
│   ├── Library/
│   │   ├── SoundLibrary.h/cpp       Sound database (25+ categories)
│   │   ├── LibraryScanner.h/cpp     Filesystem scanner + metadata
│   │   └── PresetManager.h/cpp      Preset load/save/import/export
│   └── UI/
│       ├── MainComponent.h/cpp
│       ├── LookAndFeel/
│       │   └── NoctraLookAndFeel.h/cpp
│       ├── Components/
│       │   ├── NavSidebar.h/cpp
│       │   ├── TopBar.h/cpp
│       │   ├── TransportBar.h/cpp
│       │   ├── BeatDNAPanel.h/cpp
│       │   ├── StepGrid.h/cpp
│       │   ├── PianoRoll.h/cpp
│       │   ├── MixerView.h/cpp
│       │   └── SoundBrowser.h/cpp
│       └── Panels/
│           ├── HomePanel.h/cpp
│           ├── SynthPanel.h/cpp
│           ├── DrumsPanel.h/cpp
│           ├── MelodyPanel.h/cpp
│           ├── BassPanel.h/cpp
│           ├── VocalPanel.h/cpp
│           ├── FXPanel.h/cpp
│           ├── ArrangePanel.h/cpp
│           ├── MixPanel.h/cpp
│           └── BrowserPanel.h/cpp
├── Resources/
│   ├── Fonts/
│   ├── Icons/
│   └── Presets/
└── Tests/
```

## 3. Technologies & Dependencies

| Component | Technology |
|-----------|-----------|
| Language | C++17 |
| Framework | JUCE 7.0.x (FetchContent) |
| Build system | CMake 3.22+ |
| Plugin format | VST3 (primary) · AU (macOS) · Standalone |
| DSP | Custom + juce::dsp namespace |
| File I/O | juce::File, juce::AudioFormatManager |
| State | juce::ValueTree + juce::AudioProcessorValueTreeState |
| Threading | Lock-free FIFO for audio↔UI, CriticalSection for library |
| Compiler (Win) | MSVC 2022 / LLVM-Clang |
| Compiler (Mac) | Xcode Clang |

## 4. Inter-Module Communication

**Audio thread** (sample-accurate): Direct calls only. Modules own their own buffers.
**Message thread** (UI events): EventBus observer pattern. No allocation, no locks.
**Cross-thread**: `juce::AbstractFifo` + ring buffer for audio→UI metering data.

```
UI knob changed → APVTS parameter → parameterChanged() → AudioEngine reads atomics
Beat DNA changed → EventBus::publish(BeatDNAChanged) → all subscribed modules update
MIDI note → MidiEngine → SynthEngine / DrumEngine voice allocation (audio thread)
Meter data → lock-free FIFO → UI timer → MixerView repaint
```

## 5. Audio Engine Architecture

```
processBlock(buffer, midi)
    │
    ├── MidiEngine::process(midi)       // route note on/off to voices
    ├── SynthEngine::process(buffer)    // polyphonic synth → stereo output
    ├── SamplerEngine::process(buffer)  // sample voices → stereo output
    ├── DrumEngine::process(buffer)     // drum voices + step clock
    └── MixerEngine::process(buffer)    // per-channel strip → master bus
            └── FXChain::process()      // inserts + sends per channel
```

## 6. VST3 Instrument Architecture

- `NoctraProcessor` extends `juce::AudioProcessor`
- `NoctraProcessor::createEditor()` → `NoctraEditor`
- APVTS owns all automatable parameters (BPM excluded — host-synced)
- State: `getStateInformation` / `setStateInformation` via `StateManager`
- Bus layout: 0 inputs, 1 stereo output + optional MIDI thru

## 7. Synth Engine Architecture

```
Voice × 16 (polyphonic, voice stealing = oldest)
    │
    ├── Oscillator × 3  (osc1 + osc2 + sub, detunable, semitone offset)
    ├── Filter          (LP/HP/BP/Notch, Moog ladder model in Phase 2)
    ├── Envelope × 3    (AMP / FILTER / USER — ADSR with curve)
    ├── LFO × 2         (free-running or tempo-synced)
    └── ModMatrix       (8 sources × 8 destinations, bipolar amount)
```

## 8. Beat DNA Architecture

```
BeatDNAState {
    mood: Dark(0) ↔ Bright(1)
    energy: 0.0–1.0
    darkness: 0.0–1.0
    aggression: 0.0–1.0
    melodyComplexity: 0.0–1.0
    rhythmComplexity: 0.0–1.0
    groove: 0.0–1.0
    density: 0.0–1.0
    space: 0.0–1.0
    atmosphere: 0.0–1.0
    harmonicTension: 0.0–1.0
    organicElectronic: 0.0–1.0
    modernClassic: 0.0–1.0
    emotionalIntensity: 0.0–1.0
    stylePreset: enum (DarkReggaeton | MelodicReggaeton | LatinTrap | …)
}

BeatDNAEngine → influences:
    DrumEngine  (swing amount, pattern density, velocity variance)
    SynthEngine (filter cutoff base, chord voicing, arp rate)
    FXChain     (reverb wet, delay feedback, saturation drive)
    SongBuilder (section energy curve, variation threshold)
```

## 9. Song Builder Architecture

```
Arrangement {
    sections: [ Section ]
        Section { type, bars, patternRef, energyLevel, variation }
    timeline: bar-indexed section list
    automationCurves: [ AutomationLane ]
    tempo map: bar → BPM
}
```

## 10. FL Studio Integration Plan

FL Studio uses standard VST3 — no special SDK needed.
- MIDI input: standard (CC, notes, pitch bend, mod wheel)
- Automation: via APVTS parameter IDs exposed as VST3 parameters
- Transport sync: `AudioPlayHead::CurrentPositionInfo` → BPM + bar position
- Sample accurate MIDI: handled by JUCE's VST3 wrapper

## 11. Test Plan

| Phase | Tests |
|-------|-------|
| Phase 1 | Plugin loads in validator + FL Studio |
| Phase 2 | Synth produces audio (sine → WAV file assert) |
| Phase 2 | Sampler loads WAV without crash |
| Phase 3 | Library scanner finds and indexes test sounds |
| Phase 4 | Drum sequencer fires MIDI at correct sample positions |
| Phase 5 | Piano roll exports valid MIDI |
| Phase 6 | Beat DNA parameter changes propagate to all modules |
| Phase 7 | Song Builder generates arrangement with correct section order |
| Phase 8 | Mix bus sums to -1 dBFS max with limiter active |

## 12. Implementation Order

| Phase | Deliverable |
|-------|-----------|
| 1 (current) | Project structure, VST3 shell, UI framework, all module stubs |
| 2 | Synth engine (real DSP), Sampler (WAV), MIDI, Drum machine |
| 3 | Sound library, browser, preset system, library scan |
| 4 | Drum machine UI, groove/swing, pattern editor |
| 5 | Melody/piano roll, chord lab, bass/808 engine |
| 6 | Beat DNA full integration, style presets |
| 7 | Song Builder, arrangement timeline, section editing |
| 8 | FX chain, mixer, export (WAV/MIDI/stem) |
| 9 | Optimization, polishing, distribution |
