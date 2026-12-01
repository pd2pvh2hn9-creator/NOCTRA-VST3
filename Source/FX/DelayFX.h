#pragma once
#include <JuceHeader.h>

/**
 * DelayFX — stereo ping-pong delay with tempo sync.
 * Uses a circular buffer; feedback and wet mix controllable.
 */
class DelayFX
{
public:
    static constexpr int kMaxDelayMs = 2000;

    DelayFX()  = default;
    ~DelayFX() = default;

    void prepare(double sampleRate, int blockSize) noexcept;
    void process(juce::AudioBuffer<float>& buffer) noexcept;
    void reset()  noexcept;

    void setDelayTimeMs(float ms)   noexcept;
    void setFeedback(float fb)      noexcept { feedback_ = juce::jlimit(0.f, 0.95f, fb); }
    void setWetMix(float mix)       noexcept { wetMix_   = juce::jlimit(0.f, 1.f,   mix); }
    void setPingPong(bool pp)       noexcept { pingPong_ = pp; }
    void setEnabled(bool on)        noexcept { enabled_  = on; }

private:
    juce::AudioBuffer<float> delayBuf_;
    int    writePos_   = 0;
    int    delaySamps_ = 22050;
    double sampleRate_ = 44100.0;
    float  feedback_   = 0.4f;
    float  wetMix_     = 0.3f;
    bool   pingPong_   = true;
    bool   enabled_    = true;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DelayFX)
};
