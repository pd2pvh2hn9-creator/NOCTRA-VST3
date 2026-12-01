#pragma once
#include <JuceHeader.h>
#include "ReverbFX.h"
#include "DelayFX.h"
#include "ChorusFX.h"

class NoctraProcessor;

/**
 * FXChain — post-synth/drum effects: Reverb → Delay → Chorus.
 * Applied to the stereo master bus before the mixer.
 */
class FXChain
{
public:
    FXChain()  = default;
    ~FXChain() = default;

    void prepare(double sampleRate, int blockSize) noexcept;
    void process(juce::AudioBuffer<float>& buffer, NoctraProcessor* proc) noexcept;
    void reset()            noexcept;
    void releaseResources() noexcept;

    ReverbFX& getReverb() noexcept { return reverb_; }
    DelayFX&  getDelay()  noexcept { return delay_;  }
    ChorusFX& getChorus() noexcept { return chorus_; }

private:
    ReverbFX reverb_;
    DelayFX  delay_;
    ChorusFX chorus_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FXChain)
};
