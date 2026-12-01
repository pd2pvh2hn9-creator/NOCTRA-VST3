# NOCTRA — Build Instructions

## Requirements

| Tool | Minimum Version | Notes |
|------|----------------|-------|
| CMake | 3.22 | `cmake --version` to check |
| C++ Compiler | C++17 capable | Clang 12+, GCC 10+, MSVC 2019 |
| Git | Any | Required for JUCE FetchContent |
| Xcode (macOS) | 13+ | For AU target and code signing |
| Visual Studio (Windows) | 2019 or 2022 | For VST3 target |

JUCE 7.0.9 is downloaded automatically by CMake — no manual JUCE install needed.

---

## macOS (VST3 + AU + Standalone)

```bash
git clone https://github.com/your-org/NOCTRA.git
cd NOCTRA

# Configure (Release)
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Build all targets
cmake --build build --config Release --parallel

# Plugin output locations:
#   VST3:       ~/Library/Audio/Plug-Ins/VST3/NOCTRA.vst3
#   AU:         ~/Library/Audio/Plug-Ins/Components/NOCTRA.component
#   Standalone: build/NOCTRA_artefacts/Release/Standalone/NOCTRA.app
```

### Debug build (with sanitizers)
```bash
cmake -B build_debug -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined"
cmake --build build_debug --parallel
```

---

## Windows (VST3 + Standalone)

Open **x64 Native Tools Command Prompt for VS 2022**, then:

```bat
git clone https://github.com/your-org/NOCTRA.git
cd NOCTRA

cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --parallel

REM Plugin output:
REM   VST3:   %CommonProgramFiles%\VST3\NOCTRA.vst3
REM   Standalone: build\NOCTRA_artefacts\Release\Standalone\NOCTRA.exe
```

> **Note:** `COPY_PLUGIN_AFTER_BUILD TRUE` in CMakeLists.txt copies the VST3 to the system folder automatically. On Windows this may require running the build as Administrator.

---

## Linux (VST3 + Standalone)

```bash
# Install dependencies
sudo apt-get install -y build-essential cmake git \
  libasound2-dev libjack-jackd2-dev \
  libfreetype6-dev libfontconfig1-dev \
  libx11-dev libxext-dev libxrandr-dev libxcomposite-dev \
  libxinerama-dev libxcursor-dev

git clone https://github.com/your-org/NOCTRA.git
cd NOCTRA

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel

# Install VST3 manually (COPY_PLUGIN_AFTER_BUILD is noop on Linux)
mkdir -p ~/.vst3
cp -r build/NOCTRA_artefacts/Release/VST3/NOCTRA.vst3 ~/.vst3/
```

---

## Loading in FL Studio

1. Open FL Studio → **Options → Manage plugins**
2. Click **Find more plugins** and add the VST3 folder:
   - macOS: `~/Library/Audio/Plug-Ins/VST3`
   - Windows: `C:\Program Files\Common Files\VST3`
3. Scan for plugins
4. NOCTRA appears under **Instruments → VST3**

---

## Verification checklist

After loading in a DAW:

- [ ] Plugin loads without crash
- [ ] Audio output on MIDI input (C3 note → synth tone)
- [ ] Drum step sequencer triggers samples on internal BPM clock
- [ ] All 10 navigation panels open without crash
- [ ] Transport Play/Stop syncs to DAW
- [ ] Preset save/load round-trips (save → reload project → verify values)
- [ ] CPU meter stays below 15% at 44.1 kHz / 256 samples on target hardware

---

## Common issues

| Symptom | Cause | Fix |
|---------|-------|-----|
| CMake: `JUCE download failed` | No internet / proxy | Run from a network-connected shell |
| Plugin not found after build | Auto-copy failed | Copy `NOCTRA.vst3` manually (see paths above) |
| Crash on load (macOS) | Code signing | Build with `cmake -DCMAKE_OSX_ARCHITECTURES=arm64` for Apple Silicon, or `x86_64` for Intel |
| Silent output | No audio driver selected | In Standalone: **Options → Audio settings** |
| `juce_audio_basics not found` | Old CMake cache | Delete `build/` and reconfigure |
