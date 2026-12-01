# Dependency Inventory — NOCTRA VST3

Complete inventory of what can and cannot be integrated from each
researched repository, with justification for each decision.

---

## Code Dependencies

### PERMITTED FOR INTEGRATION

#### ShortCircuit XT — Sampler Architecture (MIT)

- **What to take**: Voice management pattern, zone/keymap data model,
  ADSR envelope generator structure, sample streaming logic.
- **What NOT to take**: Anything inside `libs/` (AGPL-3.0).
- **Integration scope**: Adapt, don't copy verbatim. Rewrite in
  NOCTRA style with attribution comment.
- **Attribution header**:
  ```cpp
  // Adapted from ShortCircuit XT (MIT) — Surge Synthesizer Team
  // https://github.com/surge-synthesizer/shortcircuit-xt
  ```

#### 0x808 — Step Sequencer & Drum Engine (MIT)

- **What to take**: Step sequencer data model (beat/step grid),
  drum voice routing patterns, sample trigger logic.
- **Integration scope**: Adapt and merge into existing
  `DrumEngine`/`StepSequencer` classes.
- **Attribution header**:
  ```cpp
  // Step sequencer architecture adapted from 0x808 (MIT)
  // https://github.com/averagenative/0x808
  ```

---

### REFERENCE ONLY (NOT for direct integration)

| Project     | License  | Why blocked            | What we learn                   |
|-------------|----------|------------------------|---------------------------------|
| Surge XT    | GPL-3.0  | Would force GPL on us  | Wavetable osc, filter design    |
| PULP DAW    | AGPL-3.0 | Would force AGPL on us | Clip arrangement, MIDI routing  |
| Cardinal    | GPL-3.0  | Would force GPL on us  | Modular routing, plugin hosting |
| OpenDaw     | GPL-3.0  | Would force GPL on us  | Timeline/automation curves      |

---

## Audio Asset Dependencies

### No attribution needed
- 0x808: TR-808, TR-909, TR-505, kicks, snares, hihats, percussion,
  mrk2, 808-synth, CR-78, LinnDrum, SC-8850, trap-808 Vol1

### Attribution required in UI / docs
- pearl (CC-BY 3.0 / enoe)
- trap-808 Vol2 (CC-BY 3.0 / Mailbox Badger)
- cassette, tube-808, paint-can-808, volca-modular (CC-BY 4.0 / Chris Beckstrom)
- GeneralUser GS SoundFont (S. Christian Collins)

---

## Runtime Dependencies (existing — unchanged)

- **JUCE 7.0.9** — GPL2/commercial dual — already in repo
- **Windows SDK** — MSVC build tools — system dependency
- **VST3 SDK** — Steinberg VST3 License — bundled via JUCE

*Document produced: 2026-12-01 — NOCTRA FASE 1 Dependency Investigation*
