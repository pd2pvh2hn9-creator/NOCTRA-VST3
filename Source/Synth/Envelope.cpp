#include "Envelope.h"

float Envelope::timeToRate(float seconds, double sampleRate) noexcept
{
    if (seconds <= 0.0001f) return 1.0f;
    return 1.0f / (seconds * (float)sampleRate);
}

void Envelope::prepare(double sampleRate) noexcept
{
    sampleRate_ = sampleRate;
}

void Envelope::setAttack(float seconds) noexcept
{
    attackRate_ = timeToRate(seconds, sampleRate_);
}

void Envelope::setDecay(float seconds) noexcept
{
    decayRate_ = timeToRate(seconds, sampleRate_);
}

void Envelope::setSustain(float level) noexcept
{
    sustainLevel_ = juce::jlimit(0.0f, 1.0f, level);
}

void Envelope::setRelease(float seconds) noexcept
{
    releaseRate_ = timeToRate(seconds, sampleRate_);
}

void Envelope::noteOn() noexcept
{
    stage_ = Stage::Attack;
    // Don't reset level — allows legato re-trigger from any level
}

void Envelope::noteOff() noexcept
{
    if (stage_ != Stage::Idle)
        stage_ = Stage::Release;
}

float Envelope::process() noexcept
{
    switch (stage_)
    {
        case Stage::Idle:
            return 0.0f;

        case Stage::Attack:
            level_ += attackRate_;
            if (level_ >= 1.0f)
            {
                level_ = 1.0f;
                stage_ = Stage::Decay;
            }
            break;

        case Stage::Decay:
            level_ -= decayRate_;
            if (level_ <= sustainLevel_)
            {
                level_ = sustainLevel_;
                stage_ = Stage::Sustain;
            }
            break;

        case Stage::Sustain:
            level_ = sustainLevel_;
            break;

        case Stage::Release:
            level_ -= releaseRate_;
            if (level_ <= 0.0f)
            {
                level_ = 0.0f;
                stage_ = Stage::Idle;
            }
            break;
    }

    return level_;
}
