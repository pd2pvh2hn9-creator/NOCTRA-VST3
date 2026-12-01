#pragma once
#include <JuceHeader.h>

/**
 * ChorusFX — stereo chorus / flanger using a modulated delay line.
 * LFO modulates delay time; wet/dry mix + depth + rate controls.
 */
class ChorusFX
{
public:
    static constexpr int kMaxDelayMs = 40;

    ChorusFX()  = default;
    ~ChorusFX() = default;

    void prepare(double sampleRate, int blockSize) noexcept;
    void process(juce::AudioBuffer<float>& buffer) noexcept;
    void reset()  noexcept;

    void setRate(float hz)       noexcept { lfoHz_  = juce::jlimit(0.01f, 10.f, hz); }
    void setDepth(float depth)   noexcept { depth_  = juce::jlimit(0.f, 1.f, depth); }
    void setWetMix(float mix)    noexcept { wetMix_ = juce::jlimit(0.f, 1.f, mix);   }
    void setEnabled(bool on)     noexcept { enabled_ = on; }

private:
    juce::AudioBuffer<float> delayBuf_;
    int     writePos_   = 0;
    double  sampleRate_ = 44100.0;
    float   lfoHz_      = 0.5f;
    float   depth_      = 0.3f;
    float   wetMix_     = 0.3f;
    float   lfoPhase_   = 0.f;
    bool    enabled_    = true;

    float lfoSample() noexcept;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChorusFX)
};
