#include "FXChain.h"
#include "Core/NoctraProcessor.h"
#include "Core/ParameterIDs.h"

void FXChain::prepare(double sampleRate, int blockSize) noexcept
{
    reverb_.prepare(sampleRate, blockSize);
    delay_ .prepare(sampleRate, blockSize);
    chorus_.prepare(sampleRate, blockSize);
}

void FXChain::reset() noexcept
{
    reverb_.reset();
    delay_ .reset();
    chorus_.reset();
}

void FXChain::releaseResources() noexcept
{
    reset();
}

void FXChain::process(juce::AudioBuffer<float>& buffer, NoctraProcessor* proc) noexcept
{
    if (!proc) return;
    auto& apvts = proc->getAPVTS();

    // Read FX parameters from APVTS
    float reverbWet  = *apvts.getRawParameterValue(ParamID::FxReverbWet);
    float reverbRoom = *apvts.getRawParameterValue(ParamID::FxReverbRoom);
    float reverbDamp = *apvts.getRawParameterValue(ParamID::FxReverbDamp);
    float delayTime  = *apvts.getRawParameterValue(ParamID::FxDelayTime);
    float delayFb    = *apvts.getRawParameterValue(ParamID::FxDelayFeedback);
    float delayWet   = *apvts.getRawParameterValue(ParamID::FxDelayWet);

    reverb_.setWetLevel(reverbWet);
    reverb_.setDryLevel(1.0f - reverbWet * 0.5f);
    reverb_.setRoomSize(reverbRoom);
    reverb_.setDamping(reverbDamp);

    delay_.setDelayTimeMs(delayTime);
    delay_.setFeedback(delayFb);
    delay_.setWetMix(delayWet);

    // FX order: Reverb → Delay → Chorus
    reverb_.process(buffer);
    delay_ .process(buffer);
    chorus_.process(buffer);
}
