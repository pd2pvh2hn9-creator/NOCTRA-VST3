#pragma once
#include <JuceHeader.h>
#include "AudioEngine.h"
#include "MidiEngine.h"
#include "StateManager.h"
#include "EventBus.h"
#include "ParameterIDs.h"
#include "../SongBuilder/SongBuilder.h"
#include "../Library/SoundLibrary.h"
#include "../Library/PresetManager.h"
#include "../BeatDNA/BeatDNAEngine.h"

// ─── NoctraProcessor ─────────────────────────────────────────────────────────
// The root VST3 AudioProcessor. Everything else is owned here or reachable here.

class NoctraProcessor final : public juce::AudioProcessor,
                              public juce::AudioProcessorValueTreeState::Listener
{
public:
    NoctraProcessor();
    ~NoctraProcessor() override;

    // ── AudioProcessor ─────────────────────────────────────────────────────
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "NOCTRA"; }
    bool   acceptsMidi()  const override { return true;  }
    bool   producesMidi() const override { return false; }
    bool   isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }

    int  getNumPrograms()    override { return 1; }
    int  getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Init"; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // ── APVTS ────────────────────────────────────────────────────────────
    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts_; }

    // ── Sub-systems ───────────────────────────────────────────────────────
    AudioEngine&   getAudioEngine()  { return audioEngine_;  }
    MidiEngine&    getMidiEngine()   { return midiEngine_;   }
    StateManager&  getStateManager() { return stateManager_; }
    EventBus&      getEventBus()     { return eventBus_;     }
    SongBuilder&   getSongBuilder()  { return songBuilder_;  }
    SoundLibrary&  getSoundLibrary() { return soundLibrary_; }
    PresetManager& getPresetManager(){ return presetManager_;}
    BeatDNAEngine& getBeatDNA()      { return beatDNA_;      }

    // ── Transport ─────────────────────────────────────────────────────────
    double getBpm()     const { return bpm_.load(std::memory_order_relaxed); }
    void   setBpm(double v)   { bpm_.store(v, std::memory_order_relaxed); }

    // Position in seconds (updated each block from host transport)
    double getPositionSeconds() const noexcept
        { return positionSeconds_.load(std::memory_order_relaxed); }

    // Manual play state override — effective in standalone mode only
    // (host transport overwrites playing_ each block in plugin mode).
    void setPlayingOverride(bool v) noexcept
        { playing_.store(v, std::memory_order_relaxed); }

    juce::String getCurrentKey()    const { return currentKey_; }
    void         setCurrentKey(const juce::String& k) { currentKey_ = k; }

    bool  isPlaying()   const { return playing_.load(); }

private:
    // ── Parameter layout ─────────────────────────────────────────────────
    static juce::AudioProcessorValueTreeState::ParameterLayout
        createParameterLayout();

    void parameterChanged(const juce::String& id, float value) override;

    // ── Members ───────────────────────────────────────────────────────────
    juce::AudioProcessorValueTreeState apvts_;

    AudioEngine   audioEngine_;
    MidiEngine    midiEngine_;
    StateManager  stateManager_;
    EventBus      eventBus_;
    SongBuilder   songBuilder_;
    SoundLibrary  soundLibrary_;
    PresetManager presetManager_;
    BeatDNAEngine beatDNA_;

    std::atomic<double> bpm_            { 120.0 };
    std::atomic<double> positionSeconds_{ 0.0   };
    juce::String        currentKey_     { "F Minor" };
    std::atomic<bool>   playing_        { false };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(NoctraProcessor)
};
