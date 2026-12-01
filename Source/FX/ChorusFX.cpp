#include "ChorusFX.h"

void ChorusFX::prepare(double sampleRate, int /*blockSize*/) noexcept
{
    sampleRate_ = sampleRate;
    int maxSamps = (int)(sampleRate * kMaxDelayMs / 1000.0) + 4;
    delayBuf_.setSize(2, maxSamps);
    reset();
}

void ChorusFX::reset() noexcept
{
    delayBuf_.clear();
    writePos_  = 0;
    lfoPhase_  = 0.f;
}

float ChorusFX::lfoSample() noexcept
{
    float val = std::sin(lfoPhase_ * juce::MathConstants<float>::twoPi);
    lfoPhase_ += lfoHz_ / (float)sampleRate_;
    if (lfoPhase_ >= 1.f) lfoPhase_ -= 1.f;
    return val; // -1..1
}

void ChorusFX::process(juce::AudioBuffer<float>& buffer) noexcept
{
    if (!enabled_) return;

    const int ns  = buffer.getNumSamples();
    const int len = delayBuf_.getNumSamples();

    auto* dL  = delayBuf_.getWritePointer(0);
    auto* dR  = delayBuf_.getWritePointer(1);
    auto* inL = buffer.getWritePointer(0);
    auto* inR = buffer.getWritePointer(buffer.getNumChannels() > 1 ? 1 : 0);

    // Base delay = kMaxDelayMs/4 ms
    float baseMs    = (float)kMaxDelayMs * 0.25f;
    float depthMs   = baseMs * depth_;

    for (int s = 0; s < ns; ++s)
    {
        float lfo = lfoSample();

        // Modulated delay in samples (stereo: invert LFO for R)
        float delMsL = baseMs + lfo         * depthMs;
        float delMsR = baseMs + (-lfo + 0.1f) * depthMs;  // slight offset

        int delSampL = juce::jlimit(1, len - 1, (int)(delMsL * sampleRate_ / 1000.0));
        int delSampR = juce::jlimit(1, len - 1, (int)(delMsR * sampleRate_ / 1000.0));

        int rL = (writePos_ - delSampL + len) % len;
        int rR = (writePos_ - delSampR + len) % len;

        float choL = dL[rL];
        float choR = dR[rR];

        dL[writePos_] = inL[s];
        dR[writePos_] = inR[s];

        inL[s] = inL[s] * (1.f - wetMix_) + choL * wetMix_;
        inR[s] = inR[s] * (1.f - wetMix_) + choR * wetMix_;

        writePos_ = (writePos_ + 1) % len;
    }
}
