# FASE 2 — Comparación funcional NOCTRA vs Referencia

## Estado actual de NOCTRA (módulo por módulo)

### ✅ Implementado y funcional

| Módulo              | Estado       | Detalles                                                        |
|---------------------|--------------|-----------------------------------------------------------------|
| SamplerEngine       | ✅ Funcional  | 8 pads, one-shot/loop/reverse, pitch-shift, async loader        |
| SamplePlayer        | ✅ Funcional  | Interpolación lineal, velocity, pitch ratio, loop points        |
| SampleLoader        | ✅ Funcional  | WAV/AIFF/FLAC/OGG via JUCE, background thread                   |
| StepSequencer       | ✅ Funcional  | 8 tracks, swing, BPM-driven, host transport, HomePanel wired    |
| DrumEngine          | ✅ Funcional  | Wraps StepSequencer, kick/snare routing, trigger callbacks       |
| SynthEngine         | ✅ Funcional  | 16-voice poliphónico, voice stealing oldest-note                |
| Voice               | ✅ Funcional  | 2 osciladores + filtro + 2 envelopes + 2 LFOs + ModMatrix        |
| Oscillator          | ✅ Funcional  | 5 formas (Sine/Saw/Square/Triangle/Noise) + PolyBLEP anti-alias |
| Envelope            | ✅ Funcional  | ADSR lineal                                                      |
| Filter              | ✅ Funcional  | Existe, necesita verificar calidad (biquad/LP/HP)               |
| LFO                 | ✅ Funcional  | Existe, conectado a ModMatrix en Voice                           |
| MixerEngine         | ✅ Funcional  | Bus routing, panning, master bus                                |
| FXChain             | ✅ Funcional  | Chorus, Delay, Reverb                                           |
| TransportBar        | ✅ Funcional  | Lectura real de posición/BPM/picos (arreglado en FASE anterior) |
| PianoRoll           | ✅ Funcional  | NoteEvents, mouse click/drag, renderizado (arreglado)           |
| NoctraLookAndFeel   | ✅ Intacto    | Estética NOCTRA — NO tocar                                      |

### ⚠️ Existe pero incompleto o stub

| Módulo              | Estado        | Qué falta                                                        |
|---------------------|---------------|------------------------------------------------------------------|
| SongBuilder         | ⚠️ Stub        | Arrangement existe pero sin reproducción real de clips           |
| BeatDNA             | ⚠️ Parcial     | Motor generativo existe, falta trigger correcto a DrumEngine     |
| VocalPanel          | ⚠️ Stub        | Panel existe, sin motor de voz real                              |
| PresetManager       | ⚠️ Parcial     | Existe, falta librería de presets de fábrica                    |
| LibraryScanner      | ⚠️ Parcial     | Escanea disco, falta apuntar a Resources/ del plugin             |

### ❌ Completamente ausente

| Módulo              | Estado    | Impacto                                                          |
|---------------------|-----------|------------------------------------------------------------------|
| Factory samples     | ❌ Ausente | Ningún sample incluido — pads vacíos al arrancar                 |
| SoundFont player    | ❌ Ausente | No hay lector .sf2 (GeneralUser GS no puede usarse aún)          |
| PianoRoll → Synth   | ❌ No wire | NoteEvents del PianoRoll no disparan SynthEngine                 |

---

## Qué ofrecen los repos de referencia (MIT/usable)

### 0x808 (MIT)
- **Factory samples**: 19 kits de batería (808, 909, 505, CR-78, LinnDrum, SC-8850, Pearl, Beckstrom...) en WAV
- **Step sequencer data model**: 16-step grid, confirmamos que NOCTRA ya tiene algo equivalente
- **Sample trigger routing**: NOCTRA ya lo tiene — no necesitamos copiar código

### ShortCircuit XT (MIT source)
- **Zone/keymap system**: mapeado nota+velocidad → muestra (multi-sample). NOCTRA no tiene esto.
- **Voice management pattern**: NOCTRA ya tiene voice stealing; no es necesario copiar
- **Mejor resampling**: NOCTRA usa interpolación lineal; ShortCircuit usa Sinc. Mejora futura.

### GeneralUser GS (redistribuible)
- **SoundFont .sf2**: 259 instrumentos GM. Requiere motor SF2 en NOCTRA.

---

## Conclusión FASE 2

Lo que realmente le falta a NOCTRA para funcionar como un plugin completo:

1. **Samples de fábrica** — crítico, el plugin arranca sin ningún sonido
2. **Wire PianoRoll → SynthEngine** — el piano roll no produce audio
3. **SoundFont player** — opcional pero de alto valor (GeneralUser GS)
4. **BeatDNA → DrumEngine trigger** — el motor generativo existe pero no dispara

*Documento producido: 2026-12-01 — NOCTRA FASE 2 Functional Comparison*
