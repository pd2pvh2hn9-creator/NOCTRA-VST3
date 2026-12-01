cmake_minimum_required(VERSION 3.22)
project(NOCTRA VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# MSVC runtime: use dynamic CRT (/MD) for both JUCE and plugin code.
# Must be set before FetchContent so JUCE targets inherit the same setting.
# Using plain "MultiThreadedDLL" (not a generator expression) to avoid
# failures during CMake's compiler ABI try_compile checks inside JUCE.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")
endif()

# ─── JUCE via FetchContent ────────────────────────────────────────────────────
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        7.0.9
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

# ─── Plugin definition ────────────────────────────────────────────────────────
juce_add_plugin(NOCTRA
    COMPANY_NAME                "NOCTRA Audio"
    COMPANY_WEBSITE             "https://noctra.audio"
    COMPANY_EMAIL               "dev@noctra.audio"
    PLUGIN_MANUFACTURER_CODE    "NKTR"
    PLUGIN_CODE                 "Nkt1"
    FORMATS                     VST3 AU Standalone
    PRODUCT_NAME                "NOCTRA"
    DESCRIPTION                 "All-in-One Beat Production System"
    VERSION                     "1.0.0"

    IS_SYNTH                    TRUE
    NEEDS_MIDI_INPUT            TRUE
    NEEDS_MIDI_OUTPUT           FALSE
    IS_MIDI_EFFECT              FALSE

    EDITOR_WANTS_KEYBOARD_FOCUS FALSE

    # Disabled in CI — no system VST3 folder available on runners
    COPY_PLUGIN_AFTER_BUILD     FALSE

    VST3_CATEGORIES             "Instrument" "Synth"
    AU_MAIN_TYPE                "kAudioUnitType_MusicDevice"
)

# ─── Sources ──────────────────────────────────────────────────────────────────
target_sources(NOCTRA PRIVATE
    # Core
    Source/Core/NoctraProcessor.cpp
    Source/Core/NoctraEditor.cpp
    Source/Core/AudioEngine.cpp
    Source/Core/EventBus.cpp
    Source/Core/StateManager.cpp
    Source/Core/MidiEngine.cpp

    # Synth
    Source/Synth/SynthEngine.cpp
    Source/Synth/Voice.cpp
    Source/Synth/Oscillator.cpp
    Source/Synth/Filter.cpp
    Source/Synth/Envelope.cpp
    Source/Synth/LFO.cpp
    Source/Synth/ModMatrix.cpp

    # Sampler
    Source/Sampler/SamplerEngine.cpp
    Source/Sampler/SamplePlayer.cpp
    Source/Sampler/SampleLoader.cpp

    # Drums
    Source/Drums/DrumEngine.cpp
    Source/Drums/DrumTrack.cpp
    Source/Drums/StepSequencer.cpp
    Source/Drums/GrooveLab.cpp

    # Beat DNA
    Source/BeatDNA/BeatDNAEngine.cpp
    Source/BeatDNA/StylePresets.cpp

    # Song Builder
    Source/SongBuilder/SongBuilder.cpp
    Source/SongBuilder/Arrangement.cpp

    # FX
    Source/FX/FXChain.cpp
    Source/FX/ReverbFX.cpp
    Source/FX/DelayFX.cpp
    Source/FX/ChorusFX.cpp

    # Mixer
    Source/Mixer/MixerEngine.cpp
    Source/Mixer/MixerChannel.cpp
    Source/Mixer/MasterBus.cpp

    # Library
    Source/Library/SoundLibrary.cpp
    Source/Library/LibraryScanner.cpp
    Source/Library/PresetManager.cpp

    # UI — LookAndFeel
    Source/UI/LookAndFeel/NoctraLookAndFeel.cpp

    # UI — Main
    Source/UI/MainComponent.cpp

    # UI — Components
    Source/UI/Components/NavSidebar.cpp
    Source/UI/Components/TopBar.cpp
    Source/UI/Components/TransportBar.cpp
    Source/UI/Components/BeatDNAPanel.cpp
    Source/UI/Components/StepGrid.cpp
    Source/UI/Components/PianoRoll.cpp
    Source/UI/Components/MixerView.cpp
    Source/UI/Components/SoundBrowser.cpp

    # UI — Panels
    Source/UI/Panels/HomePanel.cpp
    Source/UI/Panels/SynthPanel.cpp
    Source/UI/Panels/DrumsPanel.cpp
    Source/UI/Panels/MelodyPanel.cpp
    Source/UI/Panels/BassPanel.cpp
    Source/UI/Panels/VocalPanel.cpp
    Source/UI/Panels/FXPanel.cpp
    Source/UI/Panels/ArrangePanel.cpp
    Source/UI/Panels/MixPanel.cpp
    Source/UI/Panels/BrowserPanel.cpp
)

# ─── Compile definitions ──────────────────────────────────────────────────────
target_compile_definitions(NOCTRA
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_REPORT_APP_USAGE=0
        JUCE_STRICT_REFCOUNTEDPTR_SEMANTICS=1
    PRIVATE
        NOCTRA_VERSION_STRING="${PROJECT_VERSION}"
)

# ─── Link libraries ──────────────────────────────────────────────────────────
target_link_libraries(NOCTRA
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_audio_plugin_client
        juce::juce_dsp
        juce::juce_gui_basics
        juce::juce_gui_extra
        juce::juce_core
        juce::juce_data_structures
        juce::juce_events
        juce::juce_graphics
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# ─── Include directories ──────────────────────────────────────────────────────
# Source/ first — contains manual JuceHeader.h so it shadows any auto-generated one
target_include_directories(NOCTRA PRIVATE
    Source
    ${CMAKE_CURRENT_BINARY_DIR}/NOCTRA_artefacts/JuceLibraryCode
)

# ─── MSVC specifics ──────────────────────────────────────────────────────────
if(MSVC)
    target_compile_options(NOCTRA PRIVATE /W3 /WX- /MP /arch:AVX2)
endif()

# ─── Clang/GCC — platform-aware flags ────────────────────────────────────────
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    # -mavx2/-mfma only on x86_64; ARM (Apple Silicon) doesn't support them
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64")
        target_compile_options(NOCTRA PRIVATE -Wall -Wno-unused-parameter -mavx2 -mfma)
    else()
        target_compile_options(NOCTRA PRIVATE -Wall -Wno-unused-parameter)
    endif()
endif()
