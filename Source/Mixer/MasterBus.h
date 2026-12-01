#pragma once
#include <JuceHeader.h>

/**
 * MasterBus — master volume + 3-band EQ + limiter applied to final output.
 * EQ uses JUCE IIR filters (peak, low-shelf, high-shelf).
 */
class MasterBus
{
public:
    MasterBus()  = default;
    ~MasterBus() = default;

    void prepare(double sampleRate, int blockSize) noexcept;
    void process(juce::AudioBuffer<float>& buffer) noexcept;
    void reset()  noexcept;

    void setMasterVolume(float v) noexcept { masterVolume_ = juce::jlimit(0.f, 1.f, v); }
    void setLowGainDb(float db)   noexcept;
    void setMidGainDb(float db)   noexcept;
    void setHighGainDb(float db)  noexcept;

private:
    using IIRFilter   = juce::dsp::IIR::Filter<float>;
    using IIRCoeffs   = juce::dsp::IIR::Coefficients<float>;

    double sampleRate_    = 44100.0;
    float  masterVolume_  = 1.0f;

    // 3-band EQ: low-shelf @ 200Hz, peak @ 1kHz, high-shelf @ 8kHz
    IIRFilter lowFilter_[2];
    IIRFilter midFilter_[2];
    IIRFilter highFilter_[2];

    // Soft limiter threshold
    static constexpr float kLimiterThreshold = 0.98f;

    void updateLowFilter(float db)  noexcept;
    void updateMidFilter(float db)  noexcept;
    void updateHighFilter(float db) noexcept;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MasterBus)
};
