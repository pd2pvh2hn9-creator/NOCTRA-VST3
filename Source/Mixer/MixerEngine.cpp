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

    // ERROR 8b FIX: pre-allocate scratch buffer to maxBlockSize so process()
    // never allocates heap memory on the audio thread.
    scratchBuf_.setSize(2, blockSize, false, true, true);
}

void MixerEngine::process(std::array<juce::AudioBuffer<float>, kNumChannels>& sources,
                          juce::AudioBuffer<float>& output,
                          NoctraProcessor* proc) noexcept
{
    const int ns = output.getNumSamples();

    // ERROR 8b FIX: adjust scratch logical size without reallocating.
    // scratchBuf_ was allocated to maxBlockSize in prepare(); ns <= maxBlockSize.
    scratchBuf_.setSize(2, ns, false, false, /*avoidReallocating=*/true);

    // Read APVTS channel params (all IDs now real — ERROR 7 FIX)
    if (proc)
    {
        auto& apvts = proc->getAPVTS();

        channels_[Synth]  .setVolume(*apvts.getRawParameterValue(ParamID::MixSynthVol));
        channels_[Synth]  .setPan   (*apvts.getRawParameterValue(ParamID::MixSynthPan));
        channels_[Sampler].setVolume(*apvts.getRawParameterValue(ParamID::MixSamplerVol));
        channels_[Sampler].setPan   (*apvts.getRawParameterValue(ParamID::MixSamplerPan));
        channels_[Drums]  .setVolume(*apvts.getRawParameterValue(ParamID::MixDrumsVol));
        channels_[Drums]  .setPan   (*apvts.getRawParameterValue(ParamID::MixDrumsPan));

        master_.setMasterVolume(*apvts.getRawParameterValue(ParamID::MasterVolume));
        master_.setLowGainDb   (*apvts.getRawParameterValue(ParamID::MasterEQLow));
        master_.setMidGainDb   (*apvts.getRawParameterValue(ParamID::MasterEQMid));
        master_.setHighGainDb  (*apvts.getRawParameterValue(ParamID::MasterEQHigh));
    }

    output.clear();

    bool solo = anySoloed();

    for (int i = 0; i < kNumChannels; ++i)
    {
        auto& ch  = channels_[i];
        auto& src = sources[i];

        if (src.getNumSamples() != ns) continue;

        // Skip if muted, or if another channel is soloed and this one isn't
        if (ch.isMuted()) continue;
        if (solo && !ch.isSoloed()) continue;

        // ERROR 8b FIX: use pre-allocated scratchBuf_ instead of local tmp.
        // No heap allocation on the audio thread.
        scratchBuf_.clear();
        const int srcCh = juce::jmin(src.getNumChannels(), 2);
        for (int c = 0; c < srcCh; ++c)
            scratchBuf_.copyFrom(c, 0, src, c, 0, ns);

        ch.applyToBuffer(scratchBuf_);

        // Accumulate into output
        for (int c = 0; c < juce::jmin(scratchBuf_.getNumChannels(), output.getNumChannels()); ++c)
            output.addFrom(c, 0, scratchBuf_, c, 0, ns);
    }

    // Final master bus processing (volume + EQ already set above)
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
