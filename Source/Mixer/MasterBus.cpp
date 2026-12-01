#include "MasterBus.h"

void MasterBus::prepare(double sampleRate, int /*blockSize*/) noexcept
{
    sampleRate_ = sampleRate;

    // Init flat EQ
    updateLowFilter(0.0f);
    updateMidFilter(0.0f);
    updateHighFilter(0.0f);
}

void MasterBus::reset() noexcept
{
    for (int c = 0; c < 2; ++c)
    {
        lowFilter_[c].reset();
        midFilter_[c].reset();
        highFilter_[c].reset();
    }
}

void MasterBus::process(juce::AudioBuffer<float>& buffer) noexcept
{
    const int ns = buffer.getNumSamples();
    const int ch = buffer.getNumChannels();

    // Apply 3-band EQ per channel
    for (int c = 0; c < std::min(ch, 2); ++c)
    {
        auto* data = buffer.getWritePointer(c);
        for (int s = 0; s < ns; ++s)
        {
            data[s] = lowFilter_[c] .processSample(data[s]);
            data[s] = midFilter_[c] .processSample(data[s]);
            data[s] = highFilter_[c].processSample(data[s]);
        }
    }

    // Master volume
    buffer.applyGain(masterVolume_);

    // Soft limiter (tanh clamp)
    for (int c = 0; c < ch; ++c)
    {
        auto* data = buffer.getWritePointer(c);
        for (int s = 0; s < ns; ++s)
        {
            if (std::abs(data[s]) > kLimiterThreshold)
                data[s] = kLimiterThreshold * std::tanh(data[s] / kLimiterThreshold);
        }
    }
}

void MasterBus::setLowGainDb(float db)  noexcept { updateLowFilter(db);  }
void MasterBus::setMidGainDb(float db)  noexcept { updateMidFilter(db);  }
void MasterBus::setHighGainDb(float db) noexcept { updateHighFilter(db); }

void MasterBus::updateLowFilter(float db) noexcept
{
    auto coeffs = IIRCoeffs::makeLowShelf(sampleRate_, 200.0, 0.707, juce::Decibels::decibelsToGain(db));
    for (auto& f : lowFilter_) *f.coefficients = *coeffs;
}

void MasterBus::updateMidFilter(float db) noexcept
{
    auto coeffs = IIRCoeffs::makePeakFilter(sampleRate_, 1000.0, 0.707, juce::Decibels::decibelsToGain(db));
    for (auto& f : midFilter_) *f.coefficients = *coeffs;
}

void MasterBus::updateHighFilter(float db) noexcept
{
    auto coeffs = IIRCoeffs::makeHighShelf(sampleRate_, 8000.0, 0.707, juce::Decibels::decibelsToGain(db));
    for (auto& f : highFilter_) *f.coefficients = *coeffs;
}
