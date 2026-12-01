#include "SamplePlayer.h"

void SamplePlayer::prepare(double sampleRate) noexcept
{
    sampleRate_ = sampleRate;
    isPlaying_  = false;
    readPos_    = 0.0;
}

void SamplePlayer::loadSample(std::shared_ptr<SampleLoader::LoadedSample> s)
{
    juce::SpinLock::ScopedLockType lock(swapLock_);
    sample_ = std::move(s);
    isPlaying_ = false;
    readPos_   = 0.0;
}

void SamplePlayer::noteOn(int midiNote, float velocity) noexcept
{
    juce::SpinLock::ScopedTryLockType lock(swapLock_);
    if (!lock.isLocked() || !sample_ || !sample_->success) return;

    velocity_  = velocity;
    readPos_   = 0.0;
    noteHeld_  = true;
    isPlaying_ = true;

    // Pitch ratio: how much faster/slower to read vs native rate
    double nativeSR   = sample_->sampleRate;
    double semitones  = (double)(midiNote - rootNote_);
    double pitchMult  = std::pow(2.0, semitones / 12.0);
    pitchRatio_       = pitchMult * (nativeSR / sampleRate_);

    if (mode_ == PlayMode::Reverse)
    {
        const int len = sample_->buffer.getNumSamples();
        readPos_ = (double)(len - 1);
    }
}

void SamplePlayer::noteOff() noexcept
{
    noteHeld_ = false;
    if (mode_ == PlayMode::OneShot) return; // let it finish
    isPlaying_ = false;
}

void SamplePlayer::processSample(float& outL, float& outR) noexcept
{
    juce::SpinLock::ScopedTryLockType lock(swapLock_);
    if (!lock.isLocked() || !isPlaying_ || !sample_ || !sample_->success) return;

    const auto& buf = sample_->buffer;
    const int   len = buf.getNumSamples();
    const int   ch  = buf.getNumChannels();
    if (len == 0 || ch == 0) { isPlaying_ = false; return; }

    const int loopS = (int)(loopStart_ * (len - 1));
    const int loopE = (int)(loopEnd_   * (len - 1));

    // Read & interpolate
    float L = 0.f, R = 0.f;
    if (ch >= 2)
    {
        L = interpolate(buf.getReadPointer(0), len, readPos_);
        R = interpolate(buf.getReadPointer(1), len, readPos_);
    }
    else
    {
        L = R = interpolate(buf.getReadPointer(0), len, readPos_);
    }

    outL += L * gain_ * velocity_;
    outR += R * gain_ * velocity_;

    // Advance read position
    if (mode_ == PlayMode::Reverse)
    {
        readPos_ -= pitchRatio_;
        if (mode_ == PlayMode::Reverse && readPos_ < 0.0)
            isPlaying_ = false;
    }
    else
    {
        readPos_ += pitchRatio_;

        if (mode_ == PlayMode::Loop)
        {
            if (readPos_ >= (double)loopE && loopE > loopS)
                readPos_ = (double)loopS;
        }
        else // OneShot
        {
            if (readPos_ >= (double)len)
                isPlaying_ = false;
        }
    }
}

float SamplePlayer::interpolate(const float* data, int length, double pos) const noexcept
{
    if (pos < 0.0 || pos >= (double)(length - 1)) return 0.f;

    int   i0 = (int)pos;
    int   i1 = i0 + 1;
    float t  = (float)(pos - i0);

    if (i1 >= length) i1 = length - 1;

    return data[i0] + t * (data[i1] - data[i0]);
}
