#pragma once
#include <JuceHeader.h>

/**
 * ReverbFX — Schroeder-style algorithmic reverb wrapping juce::Reverb.
 */
class ReverbFX
{
public:
    ReverbFX()  = default;
    ~ReverbFX() = default;

    void prepare(double sampleRate, int blockSize) noexcept;
    void process(juce::AudioBuffer<float>& buffer) noexcept;
    void reset()  noexcept;

    void setRoomSize(float v)    noexcept;  // 0..1
    void setDamping(float v)     noexcept;  // 0..1
    void setWetLevel(float v)    noexcept;  // 0..1
    void setDryLevel(float v)    noexcept;  // 0..1
    void setWidth(float v)       noexcept;  // 0..1
    void setEnabled(bool on)     noexcept { enabled_ = on; }

private:
    juce::Reverb reverb_;
    bool  enabled_ = true;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ReverbFX)
};
