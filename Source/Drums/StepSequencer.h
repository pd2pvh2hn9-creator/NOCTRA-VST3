#pragma once
#include <JuceHeader.h>
#include "DrumTrack.h"
#include <array>
#include <functional>

/**
 * StepSequencer — clock-driven step sequencer for the drum engine.
 * Advances currentStep_ on each processBlock call based on host BPM + PPQ.
 * Fires callbacks when a step becomes active.
 */
class StepSequencer
{
public:
    static constexpr int kNumTracks = 8;    // kick, snare, hh-cl, hh-op, perc1-4

    StepSequencer();
    ~StepSequencer() = default;

    void prepare(double sampleRate) noexcept;

    /**
     * Called per audio block.
     * @param numSamples  block length
     * @param bpm         current tempo in BPM
     * @param isPlaying   host transport playing
     * @param callback    called with (sampleOffset, trackIndex, velocity) for each hit
     */
    using StepCallback = std::function<void(int sampleOffset, int trackIndex, uint8_t velocity)>;
    void processBlock(int numSamples, double bpm, bool isPlaying,
                      const StepCallback& callback) noexcept;

    void reset() noexcept;
    void setSwing(float amount) noexcept { swing_ = juce::jlimit(0.f, 0.5f, amount); }

    DrumTrack& getTrack(int idx) { return tracks_[idx]; }
    const DrumTrack& getTrack(int idx) const { return tracks_[idx]; }

    int  getCurrentStep() const noexcept { return currentStep_; }

private:
    std::array<DrumTrack, kNumTracks> tracks_;

    double  sampleRate_      = 44100.0;
    double  samplesPerStep_  = 0.0;
    double  stepAccumulator_ = 0.0;
    int     currentStep_     = 0;
    float   swing_           = 0.0f; // 0=straight, 0.5=max swing

    bool    wasPlaying_      = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StepSequencer)
};
