# FASE 3 — Plan de Integración NOCTRA

Prioridades ordenadas por impacto en funcionalidad real del plugin.

---

## Prioridad 1 — Factory Sample Library (FASE 5)

**Qué**: Importar las muestras CC0/CC-BY de 0x808 al repo bajo `Resources/Samples/`

**Cómo**:
1. Crear script `scripts/download_samples.sh` que descarga desde GitHub raw URLs
2. Integrar el script en `.github/workflows/build.yml` como paso pre-build
3. Los WAV quedan disponibles durante la compilación y se empaquetan con el VST3

**Estructura de destino**:
```
Resources/
  Samples/
    Classic/
      TR-808/        ← samples/808/ (26 WAV, royalty-free)
      TR-909/        ← samples/909/ (royalty-free)
      TR-505/        ← samples/505/ (royalty-free)
      CR-78/         ← samples/cr-78-real/ (Public Domain)
      LinnDrum/      ← samples/linndrum/ (Public Domain)
      SC-8850/       ← samples/sc8850/ (PD Mark 1.0)
      808-Synth/     ← samples/808-synth/ (royalty-free)
    Misc/
      Kicks/         ← samples/kicks/ (royalty-free)
      Snares/        ← samples/snares/ (royalty-free)
      HiHats/        ← samples/hihats/ (royalty-free)
      Percussion/    ← samples/percussion/ (royalty-free)
      MRK-2/         ← samples/mrk2/ (royalty-free)
    Modern/
      SubBass808/    ← samples/trap-808/ (PD + CC-BY 3.0)
    Featured/
      Pearl/         ← samples/pearl/ (CC-BY 3.0)
      Cassette808/   ← samples/cassette/ (CC-BY 4.0)
      Tube808/       ← samples/tube-808/ (CC-BY 4.0)
      PaintCan808/   ← samples/paint-can-808/ (CC-BY 4.0)
      VolcaModular/  ← samples/volca-modular/ (CC-BY 4.0)
  SoundFonts/
    GeneralUserGS.sf2  ← desde OpenDaw repo
```

**Archivos a crear/modificar**:
- `scripts/download_samples.sh` (nuevo)
- `.github/workflows/build.yml` (añadir paso de descarga)
- `Source/Library/LibraryScanner.cpp` (apuntar a Resources/ del plugin)

---

## Prioridad 2 — PianoRoll → SynthEngine Wiring (FASE 6)

**Qué**: Los NoteEvents del PianoRoll deben disparar notas reales en el SynthEngine

**Cómo**:
1. `PianoRoll` tiene un vector `notes_` de `NoteEvent` structs
2. Durante `AudioEngine::process()`, convertir NoteEvents a calls a `SynthEngine::noteOn/noteOff`
3. Usar la posición del TransportBar para saber qué notas están activas en el beat actual

**Archivos a modificar**:
- `Source/UI/Components/PianoRoll.h/.cpp` — exponer `getNotes()` thread-safely
- `Source/Core/AudioEngine.cpp` — añadir loop de NoteEvent → noteOn/noteOff
- `Source/Core/NoctraProcessor.cpp` — asegurar que PianoRoll es accesible desde audio thread

---

## Prioridad 3 — LibraryScanner apunta a Resources/ (FASE 6)

**Qué**: SoundBrowser debe mostrar los samples de fábrica automáticamente

**Cómo**:
1. En `LibraryScanner`, añadir la ruta `{pluginBundlePath}/Resources/Samples/`
2. Cargar al arrancar: escanear recursivamente y poblar SoundBrowser con los kits

**Archivos a modificar**:
- `Source/Library/LibraryScanner.h/.cpp`
- `Source/UI/Components/SoundBrowser.cpp` — conectar al LibraryScanner

---

## Prioridad 4 — BeatDNA → DrumEngine trigger (FASE 6)

**Qué**: El motor generativo BeatDNA debe poder disparar el DrumEngine

**Cómo**:
1. BeatDNAEngine genera un patrón (array de steps activados por track)
2. Ese patrón se pasa a HomePanel::padState_ + syncPatternToSequencer()
3. El StepSequencer reproduce el patrón generado

**Archivos a modificar**:
- `Source/BeatDNA/BeatDNAEngine.h/.cpp` — añadir callback de patrón generado
- `Source/UI/Panels/HomePanel.cpp` — recibir patrón de BeatDNA y sincronizar

---

## Prioridad 5 — SoundFont player (Futuro)

**Qué**: Poder usar GeneralUser GS .sf2 en el SoundBrowser/Sampler

**Cómo**: Integrar TinySoundFont (MIT, header-only) como motor .sf2
- Añadir `libs/tsf/tsf.h` al repo
- Extender SampleLoader para detectar `.sf2` y usar TSF
- Exponer en SoundBrowser como categoría "SoundFonts"

**Archivos a crear/modificar**:
- `libs/tsf/tsf.h` (nuevo — TinySoundFont MIT)
- `Source/Sampler/SoundFontPlayer.h/.cpp` (nuevo)
- `Source/Sampler/SampleLoader.cpp` (extender)

---

## Resumen de archivos por FASE

### FASE 4 (Code Integration)
Nada nuevo de código externo — NOCTRA ya tiene los motores necesarios.
La integración de ShortCircuit XT es inspiración, no copia directa.

### FASE 5 (Resource Import)
- `scripts/download_samples.sh`
- `.github/workflows/build.yml` (paso de descarga)

### FASE 6 (Control Wiring)
- `Source/Core/AudioEngine.cpp` — PianoRoll notes → SynthEngine
- `Source/Library/LibraryScanner.cpp` — Resources/Samples/ path
- `Source/UI/Components/SoundBrowser.cpp` — conectar LibraryScanner
- `Source/BeatDNA/BeatDNAEngine.cpp` — trigger DrumEngine

### FASE 7 (Testing)
- Compilar CI, bajar artefacto, probar con DAW

### FASE 8 (Release)
- pluginval, PR a main, release tag

*Documento producido: 2026-12-01 — NOCTRA FASE 3 Integration Plan*
