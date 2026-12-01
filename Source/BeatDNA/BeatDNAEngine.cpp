#include "BeatDNAEngine.h"
#include "Core/NoctraProcessor.h"
#include "Core/ParameterIDs.h"
#include "Drums/DrumEngine.h"
#include "FX/FXChain.h"

BeatDNAEngine::DNA BeatDNAEngine::readDNA(NoctraProcessor* proc) const noexcept
{
    if (!proc) return {};
    auto& apvts = proc->getAPVTS();
    DNA dna;

    auto get = [&](const char* id) -> float {
        auto* param = apvts.getRawParameterValue(id);
        return param ? param->load() : 0.5f;
    };

    dna.energy       = get(ParamID::DnaEnergy);
    dna.darkness     = get(ParamID::DnaDarkness);
    dna.complexity   = get(ParamID::DnaComplexity);
    dna.swing        = get(ParamID::DnaSwing);
    dna.brightness   = get(ParamID::DnaBrightness);
    dna.bassWeight   = get(ParamID::DnaBassWeight);
    dna.spaceDepth   = get(ParamID::DnaSpaceDepth);
    dna.groove       = get(ParamID::DnaGroove);
    dna.tension      = get(ParamID::DnaTension);
    dna.rawness      = get(ParamID::DnaRawness);
    dna.atmosphere   = get(ParamID::DnaAtmosphere);
    dna.rhythmicPush = get(ParamID::DnaRhythmicPush);
    dna.lfoIntensity = get(ParamID::DnaLfoIntensity);
    dna.styleBlend   = get(ParamID::DnaStyleBlend);

    return dna;
}

void BeatDNAEngine::applyDNA(const DNA& dna, NoctraProcessor* proc) noexcept
{
    if (!proc) return;

    // Apply swing to drum engine
    auto& drumEngine = proc->getAudioEngine().getDrumEngine();
    drumEngine.setSwing(dna.swing * 0.4f);  // max 40% swing

    // Apply space depth to FX
    auto& fxChain = proc->getAudioEngine().getFXChain();
    fxChain.getReverb().setWetLevel(dna.spaceDepth * 0.6f);
    fxChain.getDelay() .setWetMix (dna.spaceDepth * 0.4f);

    // Energy → reverb room (high energy = shorter, denser room)
    fxChain.getReverb().setRoomSize(0.3f + (1.0f - dna.energy) * 0.5f);

    // Rawness → drive on synth filter
    // (synth voices read this per-block from APVTS; DNA writes it via EventBus)
    // For Phase 1 stubs we store and let Voice::syncParameters pick up via APVTS

    lastDNA_ = dna;
}

void BeatDNAEngine::process(NoctraProcessor* proc) noexcept
{
    DNA dna = readDNA(proc);
    applyDNA(dna, proc);
}
