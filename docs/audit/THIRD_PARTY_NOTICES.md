# Third-Party Notices — NOCTRA VST3

This file documents all third-party open-source projects that were
researched for the NOCTRA integration directive (FASE 1). It records
the license of each project and what (if anything) is permitted to
be incorporated into NOCTRA.

---

## 1. Surge XT

- **Repository**: https://github.com/surge-synthesizer/surge
- **License**: GNU General Public License v3.0 (GPL-3.0)
- **What we can do**: Study and use as reference/inspiration. Direct
  code integration would require NOCTRA to be released as GPL-3.0.
- **Decision**: **Reference only.** No code copied.
- **Useful for**: Wavetable oscillator design, filter implementation
  patterns, modulation matrix architecture.

---

## 2. ShortCircuit XT

- **Repository**: https://github.com/surge-synthesizer/shortcircuit-xt
- **Source code (outside `libs/`)**: MIT License
- **Combined binaries / `libs/`**: AGPL-3.0
- **What we can do**: The MIT-licensed source outside `libs/` can be
  incorporated with attribution. Bundled third-party libs under AGPL
  must not be statically linked into a proprietary plugin.
- **Decision**: **MIT portions usable with attribution.**
- **Attribution required**: Surge Synthesizer Team / ShortCircuit XT contributors.

---

## 3. 0x808

- **Repository**: https://github.com/averagenative/0x808
- **Source code**: MIT License
- **Audio samples**: Mixed — see ASSET_LICENSES.md for full breakdown.
  Core classic machine kits (808, 909, 505, kicks, snares, hi-hats,
  percussion, mrk2, 808-synth) are royalty-free; additional kits
  are Public Domain or CC-BY.
- **Decision**: **Source code fully usable (MIT). Samples usable with
  per-kit attribution where required.**

---

## 4. PULP DAW

- **License**: GNU Affero General Public License v3.0 (AGPL-3.0)
- **Decision**: **Reference only.** No code copied.
- **Useful for**: Clip/pattern-based arrangement, real-time MIDI routing.

---

## 5. Cardinal

- **Repository**: https://github.com/DISTRHO/Cardinal
- **License**: GNU General Public License v3.0 (GPL-3.0)
- **Decision**: **Reference only.** No code copied.
- **Useful for**: Modular signal routing architecture, plugin hosting.

---

## 6. OpenDaw

- **Repository**: https://github.com/opendaw/opendaw
- **License**: GNU General Public License v3.0 (GPL-3.0)
- **Decision**: **Reference only (code). GeneralUser GS SoundFont
  redistributable — see ASSET_LICENSES.md.**
- **Useful for**: DAW timeline/clip engine, automation curves, mixer bus routing.

---

*Document produced: 2026-12-01 — NOCTRA FASE 1 License Investigation*
