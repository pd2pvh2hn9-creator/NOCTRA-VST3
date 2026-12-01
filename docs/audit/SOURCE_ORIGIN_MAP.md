# Source Origin Map — NOCTRA VST3

Maps every planned code adaptation and resource to its origin.
This file is the paper trail for license compliance.

---

## Code Origins

### Source/Sampler/ — SamplerEngine

| File / Class          | Origin                        | License | Notes                          |
|-----------------------|-------------------------------|---------|--------------------------------|
| `SamplerEngine.h/cpp` | Original NOCTRA code          | —       | Exists; to be enhanced         |
| Voice management      | ShortCircuit XT reference     | MIT     | Adapt pattern, rewrite in full |
| Zone mapping          | ShortCircuit XT reference     | MIT     | Adapt data model only          |
| ADSR envelope         | Original implementation       | —       | Write from scratch (textbook)  |

### Source/Drums/ — DrumEngine / StepSequencer

| File / Class          | Origin                        | License | Notes                          |
|-----------------------|-------------------------------|---------|--------------------------------|
| `DrumEngine.h/cpp`    | Original NOCTRA code          | —       | Exists; to be enhanced         |
| `StepSequencer.h/cpp` | Original NOCTRA code          | —       | Exists; to be enhanced         |
| Beat-grid data model  | 0x808 reference               | MIT     | Adapt pattern, rewrite in full |
| Sample trigger path   | 0x808 reference               | MIT     | Adapt, rewrite in full         |

### Source/UI/ — All panels

| File / Class          | Origin                        | Notes                           |
|-----------------------|-------------------------------|---------------------------------|
| All UI panels         | Original NOCTRA code          | DO NOT modify visual identity   |
| PianoRoll             | Original NOCTRA code          | NoteEvent system wired in fixes |
| HomePanel (pad grid)  | Original NOCTRA code          | syncPatternToSequencer wired    |

---

## Audio Asset Origins

### Resources/Samples/Classic/TR-808/
- **Source**: `samples/808/` — 0x808 repo (royalty-free)
- **26 WAV files**: BD, CH, CP, OH, SD5, CB, CL, CY, HC, HT, LC, LT, MA, MC, MT, OH, RS
- **Attribution**: None required

### Resources/Samples/Classic/TR-909/
- **Source**: `samples/909/` — 0x808 repo (royalty-free)
- **Attribution**: None required

### Resources/Samples/Classic/TR-505/
- **Source**: `samples/505/` — 0x808 repo (royalty-free)
- **Attribution**: None required

### Resources/Samples/Misc/Kicks/, Snares/, HiHats/, Percussion/
- **Source**: `samples/kicks|snares|hihats|percussion/` — 0x808 (royalty-free)
- **Attribution**: None required

### Resources/Samples/Classic/MRK-2/
- **Source**: `samples/mrk2/` — 0x808 (royalty-free)
- **Attribution**: None required

### Resources/Samples/Classic/808-Synth/
- **Source**: `samples/808-synth/` — 0x808 (royalty-free)
- **Attribution**: None required

### Resources/Samples/Classic/CR-78/
- **Source**: `samples/cr-78-real/` — 0x808 (Public Domain)
- **Original**: http://www.boxedear.com/free.html
- **Attribution**: None required

### Resources/Samples/Classic/LinnDrum/
- **Source**: `samples/linndrum/` — 0x808 (Public Domain)
- **Original**: http://machines.hyperreal.org/manufacturers/Linn/LinnDrum/
- **Attribution**: None required

### Resources/Samples/Classic/SC-8850/
- **Source**: `samples/sc8850/` — 0x808 (PD Mark 1.0)
- **Attribution**: None required (courtesy: "Paisley Computer")

### Resources/Samples/Modern/SubBass808/
- **Source**: `samples/trap-808/` — 0x808
- **License**: Vol 1 = PD Mark 1.0, Vol 2 = CC-BY 3.0
- **Attribution (Vol 2)**: "Mailbox Badger Drum Samples Vol 2"

### Resources/Samples/Featured/Pearl/
- **Source**: `samples/pearl/` — 0x808 (CC-BY 3.0)
- **Attribution**: "Pearl Master Studio — enoe"

### Resources/Samples/Featured/Cassette808/
- **Source**: `samples/cassette/` — 0x808 (CC-BY 4.0)
- **Attribution**: "Beckstrom's Weird TR-808 — Chris Beckstrom"
- **Source URL**: https://archive.org/details/808_variations

### Resources/Samples/Featured/Tube808/
- **Source**: `samples/tube-808/` — 0x808 (CC-BY 4.0)
- **Attribution**: "Beckstrom's Weird TR-808 — Chris Beckstrom"

### Resources/Samples/Featured/PaintCan808/
- **Source**: `samples/paint-can-808/` — 0x808 (CC-BY 4.0)
- **Attribution**: "Beckstrom's Weird TR-808 — Chris Beckstrom"

### Resources/Samples/Featured/VolcaModular/
- **Source**: `samples/volca-modular/` — 0x808 (CC-BY 4.0)
- **Attribution**: "Beckstrom Korg Volca Modular — Chris Beckstrom"

### Resources/SoundFonts/GeneralUserGS.sf2
- **Source**: OpenDaw repo / S. Christian Collins
- **License**: Free for use and redistribution with attribution
- **Attribution**: "GeneralUser GS — S. Christian Collins"

---

*Document produced: 2026-12-01 — NOCTRA FASE 1 Source Origin Mapping*
