#pragma once
#include <JuceHeader.h>
#include "SamplePlayer.h"
#include "SampleLoader.h"
#include <array>

class NoctraProcessor;

/**
 * SamplerEngine — 8-pad sample playback engine.
 * Each pad has its own SamplePlayer (one-shot or loop).
 * MIDI notes 36–43 (C2–G2) trigger pads 0–7 by default.
 */
class SamplerEngine
{
public:
    static constexpr int kNumPads = 8;

    SamplerEngine();
    ~SamplerEngine() = default;

    void prepare(double sampleRate, int blockSize, NoctraProcessor* proc) noexcept;
    void process(juce::AudioBuffer<float>& buffer) noexcept;
    void releaseResources() noexcept;

    void noteOn (int midiNote, int velocity) noexcept;
    void noteOff(int midiNote)               noexcept;

    /** Load a sample file into a pad slot (message thread). */
    void loadSampleForPad(int padIndex, const juce::File& file);

    /** Set pad root note (the MIDI note that plays at original pitch). */
    void setPadRootNote(int padIndex, int midiNote);

    SampleLoader& getLoader() noexcept { return loader_; }

private:
    std::array<SamplePlayer, kNumPads> players_;
    SampleLoader loader_;

    // Maps incoming MIDI note to pad index
    int noteToPad(int midiNote) const noexcept;

    double sampleRate_ = 44100.0;
    NoctraProcessor* processor_ = nullptr;

    // Pad trigger note offsets (default: C2=36 .. G2=43)
    static constexpr int kBaseMidi = 36;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SamplerEngine)
};
