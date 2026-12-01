#pragma once
#include <JuceHeader.h>
#include "SampleLoader.h"

/**
 * SamplePlayer — plays back a loaded AudioBuffer with pitch-shifting via
 * linear interpolation. Supports loop, one-shot, and reverse modes.
 * Not thread-safe: all calls from audio thread only.
 */
class SamplePlayer
{
public:
    enum class PlayMode { OneShot, Loop, Reverse };

    SamplePlayer() = default;
    ~SamplePlayer() = default;

    void prepare(double sampleRate) noexcept;

    /** Set the sample to play. Called from message thread; use swapBuffer(). */
    void loadSample(std::shared_ptr<SampleLoader::LoadedSample> sample);

    void noteOn (int midiNote, float velocity) noexcept;
    void noteOff() noexcept;
    void processSample(float& outL, float& outR) noexcept;

    bool isActive() const noexcept { return isPlaying_; }

    void setRootNote(int midiNote) noexcept { rootNote_ = midiNote; }
    void setPlayMode(PlayMode m)   noexcept { mode_ = m; }
    void setLoopStart(double norm) noexcept { loopStart_ = norm; }
    void setLoopEnd(double norm)   noexcept { loopEnd_   = norm; }
    void setGain(float g)          noexcept { gain_       = g; }

private:
    std::shared_ptr<SampleLoader::LoadedSample> sample_;
    juce::SpinLock  swapLock_;

    double   sampleRate_   = 44100.0;
    double   readPos_      = 0.0;      // fractional sample position
    double   pitchRatio_   = 1.0;      // native-rate-adjusted pitch ratio
    bool     isPlaying_    = false;
    bool     noteHeld_     = false;

    int      rootNote_     = 60;       // MIDI C4
    float    velocity_     = 1.0f;
    float    gain_         = 1.0f;
    PlayMode mode_         = PlayMode::OneShot;
    double   loopStart_    = 0.0;      // 0..1 normalised
    double   loopEnd_      = 1.0;

    // Linear interpolation helper
    float interpolate(const float* data, int length, double pos) const noexcept;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SamplePlayer)
};
