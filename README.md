# NOCTRA VST3
All-in-One Beat Production System — VST3/AU plugin built with JUCE 7.

## Quick build (local)
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## CI builds
Every push to `main` triggers GitHub Actions.
Download the compiled .vst3 from the **Actions** tab → latest run → Artifacts.

