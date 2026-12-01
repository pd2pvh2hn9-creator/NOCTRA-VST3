#include "MixerEngine.h"
#include "Core/NoctraProcessor.h"
#include "Core/ParameterIDs.h"

MixerEngine::MixerEngine()
{
    channels_[Synth]   .name = "Synth";
    channels_[Sampler] .name = "Sampler";
    channels_[Drums]   .name = "Drums";
    channels_[External].name = "External";
}

void MixerEngine::prepare(double sampleRate, int blockSize) noexcept
{
    master_.prepare(sampleRate, blockSize);
}

void MixerEngine::process(std::array<juce::AudioBuffer<float>, kNumChannels>& sources,
                          juce::AudioBuffer<float>& output,
                          NoctraProcessor* proc) noexcept
{
    // Read APVTS channel params
    if (proc)
    {
        auto& apvts = proc->getAPVTS();

        channels_[Synth] .setVolume(*apvts.getRawParameterValue(ParamID::MixSynthVol));
        channels_[Synth] .setPan   (*apvts.getRawParameterValue(ParamID::MixSynthPan));
        channels_[Drums] .setVolume(*apvts.getRawParameterValue(ParamID::MixDrumsVol));
        channels_[Drums] .setPan   (*apvts.getRawParameterValue(ParamID::MixDrumsPan));

        float masterVol = *apvts.getRawParameterValue(ParamID::MasterVolume);
        master_.setMasterVolume(masterVol);
    }

    output.clear();

    bool solo = anySoloed();

    for (int i = 0; i < kNumChannels; ++i)
    {
        auto& ch  = channels_[i];
        auto& src = sources[i];

        if (src.getNumSamples() != output.getNumSamples()) continue;

        // Skip if muted, or if another channel is soloed and this one isn't
        if (ch.isMuted()) continue;
        if (solo && !ch.isSoloed()) continue;

        // Apply volume + pan to a copy
        juce::AudioBuffer<float> tmp(src.getNumChannels(), src.getNumSamples());
        for (int c = 0; c < src.getNumChannels(); ++c)
            tmp.copyFrom(c, 0, src, c, 0, src.getNumSamples());

        ch.applyToBuffer(tmp);

        // Add to output
        for (int c = 0; c < std::min(tmp.getNumChannels(), output.getNumChannels()); ++c)
            output.addFrom(c, 0, tmp, c, 0, output.getNumSamples());
    }

    // Final master bus processing
    master_.process(output);
}

void MixerEngine::processMaster(juce::AudioBuffer<float>& mixedOutput) noexcept
{
    master_.process(mixedOutput);
}

void MixerEngine::releaseResources() noexcept
{
    // Nothing to release on the mixer side
}

bool MixerEngine::anySoloed() const noexcept
{
    for (const auto& ch : channels_)
        if (ch.isSoloed()) return true;
    return false;
}
