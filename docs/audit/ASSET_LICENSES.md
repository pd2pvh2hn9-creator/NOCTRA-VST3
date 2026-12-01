# Audio Asset Licenses — NOCTRA VST3

Full breakdown of all audio resources identified during FASE 1
for potential inclusion in NOCTRA's factory library.

---

## 0x808 Drum Sample Kits

Source: https://github.com/averagenative/0x808/tree/main/samples
Project license: MIT (code) / mixed (samples — see below)
Format: WAV (16-bit mono)

### Royalty-Free / No Attribution Required

| Directory      | Machine                       | Key Voices                             | Usable? |
|----------------|-------------------------------|----------------------------------------|:-------:|
| `808/`         | Roland TR-808                 | BD, CH, CP, OH, SD, CB, CL, CY, RS... | ✅ Yes   |
| `909/`         | Roland TR-909                 | BD, SD, CH, OH, CY, CR, CL...         | ✅ Yes   |
| `505/`         | Roland TR-505                 | BD, SD, CH, OH, RS, CB...             | ✅ Yes   |
| `kicks/`       | Assorted kicks                | Multiple character kicks               | ✅ Yes   |
| `snares/`      | Assorted snares               | Multiple character snares              | ✅ Yes   |
| `hihats/`      | Assorted hi-hats              | Closed, open, pedal                    | ✅ Yes   |
| `percussion/`  | Assorted percussion           | Claps, toms, shakers, etc.             | ✅ Yes   |
| `mrk2/`        | MRK-2 drum kit                | Full drum kit voices                   | ✅ Yes   |
| `808-synth/`   | 808-style synthesized         | Kick, bass, perc one-shots             | ✅ Yes   |

### Public Domain (No Attribution Required)

| Directory      | Machine                | License              | Usable? |
|----------------|------------------------|:--------------------:|:-------:|
| `cr-78-real/`  | Roland CompuRhythm CR-78 | Public Domain      | ✅ Yes   |
| `linndrum/`    | LinnDrum LM-2          | Public Domain        | ✅ Yes   |
| `sc8850/`      | Roland SC-8850         | PD Mark 1.0          | ✅ Yes   |
| `trap-808/`    | Mailbox Badger Vol 1   | CC PD Mark 1.0       | ✅ Yes   |

### Attribution Required (CC-BY — Usable With Credit)

| Directory        | Author            | License     | Attribution Required              |
|------------------|-------------------|:-----------:|-----------------------------------|
| `pearl/`         | enoe              | CC-BY 3.0   | "Pearl Master Studio — enoe"      |
| `trap-808/` Vol2 | Mailbox Badger    | CC-BY 3.0   | "Mailbox Badger Drum Samples"     |
| `cassette/`      | Chris Beckstrom   | CC-BY 4.0   | "Beckstrom's Weird TR-808"        |
| `tube-808/`      | Chris Beckstrom   | CC-BY 4.0   | "Beckstrom's Weird TR-808"        |
| `paint-can-808/` | Chris Beckstrom   | CC-BY 4.0   | "Beckstrom's Weird TR-808"        |
| `volca-modular/` | Chris Beckstrom   | CC-BY 4.0   | "Beckstrom Korg Volca Modular"    |

---

## GeneralUser GS SoundFont

- **Source**: Bundled in OpenDaw repo / S. Christian Collins
- **License**: Free for use in any project, commercial or not.
  Redistribution allowed with attribution.
- **Attribution**: "GeneralUser GS — S. Christian Collins"
- **Format**: `.sf2`
- **Decision**: ✅ **Usable** — include in NOCTRA's SoundFont browser.

---

## Summary Decision Table

| Asset Group                    | Decision              | Target Path                       |
|--------------------------------|-----------------------|-----------------------------------|
| TR-808 / 909 / 505 samples     | ✅ Import directly    | `Resources/Samples/Classic/`      |
| Kicks / Snares / Hihats        | ✅ Import directly    | `Resources/Samples/Misc/`         |
| CR-78 / LinnDrum / SC-8850     | ✅ Import directly    | `Resources/Samples/Classic/`      |
| Trap-808 Vol1 / MRK-2          | ✅ Import directly    | `Resources/Samples/Modern/`       |
| CC-BY kits (Pearl, Beckstrom)  | ✅ Import with credit | `Resources/Samples/Featured/`     |
| GeneralUser GS SoundFont       | ✅ Import with credit | `Resources/SoundFonts/`           |

*Document produced: 2026-12-01 — NOCTRA FASE 1 Asset Investigation*
