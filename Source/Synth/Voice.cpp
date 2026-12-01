#include "Voice.h"
#include "../../Core/NoctraProcessor.h"
#include "../../Core/ParameterIDs.h"

Voice::Voice()
{
    modMatrix_.clear();
}

void Voice::prepare(double sampleRate, NoctraProcessor* proc) noexcept
{
    sampleRate_ = sampleRate;
    processor_  = proc;

    for (auto& osc : oscs_)
        osc.prepare(sampleRate);

    filter_   .prepare(sampleRate);
    ampEnv_   .prepare(sampleRate);
    filterEnv_.prepare(sampleRate);
    lfo1_     .prepare(sampleRate);
    lfo2_     .prepare(sampleRate);
}

void Voice::noteOn(int midiNote, int velocity, float frequencyHz, int sampleOffset) noexcept
{
    midiNote_     = midiNote;
    velocity_     = velocity;
    freqHz_       = frequencyHz;
    sampleOffset_ = sampleOffset;
    stealing_     = false;

    // Reset oscillator phases
    for (auto& osc : oscs_)
    {
        osc.reset();
        osc.setFrequency(frequencyHz);
    }

    filter_.reset();
    lfo1_.reset();
    lfo2_.reset();

    ampEnv_   .noteOn();
    filterEnv_.noteOn();
}

void Voice::noteOff(int /*sampleOffset*/) noexcept
{
    ampEnv_   .noteOff();
    filterEnv_.noteOff();
}

void Voice::allNotesOff() noexcept
{
    ampEnv_   .noteOff();
    filterEnv_.noteOff();
}

void Voice::syncParameters() noexcept
{
    if (!processor_) return;
    auto& apvts = processor_->getAPVTS();

    // Oscillator 1
    int   osc1Wave  = (int)*apvts.getRawParameterValue(ParamID::Osc1Wave);
    int   osc1Tune  = (int)*apvts.getRawParameterValue(ParamID::Osc1Tune);
    float osc1Fine  = *apvts.getRawParameterValue(ParamID::Osc1Fine);
    float osc1Level = *apvts.getRawParameterValue(ParamID::Osc1Level);
    float osc1PW    = *apvts.getRawParameterValue(ParamID::Osc1PulseWidth);

    oscs_[0].setWaveform(static_cast<Oscillator::Waveform>(osc1Wave));
    oscs_[0].setLevel(osc1Level);
    oscs_[0].setPulseWidth(osc1PW);
    oscs_[0].setDetuneCents((float)osc1Tune * 100.0f + osc1Fine);
    oscs_[0].setFrequency(freqHz_);

    // Oscillator 2
    int   osc2Wave  = (int)*apvts.getRawParameterValue(ParamID::Osc2Wave);
    int   osc2Tune  = (int)*apvts.getRawParameterValue(ParamID::Osc2Tune);
    float osc2Fine  = *apvts.getRawParameterValue(ParamID::Osc2Fine);
    float osc2Level = *apvts.getRawParameterValue(ParamID::Osc2Level);
    float osc2PW    = *apvts.getRawParameterValue(ParamID::Osc2PulseWidth);

    oscs_[1].setWaveform(static_cast<Oscillator::Waveform>(osc2Wave));
    oscs_[1].setLevel(osc2Level);
    oscs_[1].setPulseWidth(osc2PW);
    oscs_[1].setDetuneCents((float)osc2Tune * 100.0f + osc2Fine);
    oscs_[1].setFrequency(freqHz_);

    // Filter
    cachedCutoff_       = *apvts.getRawParameterValue(ParamID::FilterCutoff);
    cachedRes_          = *apvts.getRawParameterValue(ParamID::FilterResonance);
    cachedFilterEnvAmt_ = *apvts.getRawParameterValue(ParamID::FilterEnvAmt);

    int filterType = (int)*apvts.getRawParameterValue(ParamID::FilterType);
    filter_.setType(static_cast<Filter::Type>(filterType));
    filter_.setDrive(*apvts.getRawParameterValue(ParamID::FilterDrive));

    // Amp envelope
    ampEnv_.setAttack (*apvts.getRawParameterValue(ParamID::AmpAttack));
    ampEnv_.setDecay  (*apvts.getRawParameterValue(ParamID::AmpDecay));
    ampEnv_.setSustain(*apvts.getRawParameterValue(ParamID::AmpSustain));
    ampEnv_.setRelease(*apvts.getRawParameterValue(ParamID::AmpRelease));

    // Filter envelope
    filterEnv_.setAttack (*apvts.getRawParameterValue(ParamID::FilterAttack));
    filterEnv_.setDecay  (*apvts.getRawParameterValue(ParamID::FilterDecay));
    filterEnv_.setSustain(*apvts.getRawParameterValue(ParamID::FilterSustain));
    filterEnv_.setRelease(*apvts.getRawParameterValue(ParamID::FilterRelease));

    // LFO 1
    lfo1_.setWaveform(static_cast<LFO::Waveform>(
        (int)*apvts.getRawParameterValue(ParamID::Lfo1Wave)));
    lfo1_.setRate (*apvts.getRawParameterValue(ParamID::Lfo1Rate));
    lfo1_.setDepth(*apvts.getRawParameterValue(ParamID::Lfo1Depth));
}

void Voice::processSample(float& outL, float& outR) noexcept
{
    if (!ampEnv_.isActive()) return;

    // Oscillator mix
    float oscOut = oscs_[0].process() + oscs_[1].process();

    // Filter cutoff modulated by filter envelope
    float envModCutoff = cachedCutoff_
                         + cachedFilterEnvAmt_ * filterEnv_.process() * 10000.0f;
    envModCutoff = juce::jlimit(20.0f, 20000.0f, envModCutoff);
    filter_.setCutoff(envModCutoff);
    filter_.setResonance(cachedRes_);

    // Apply filter
    float filtered = filter_.processMono(oscOut);

    // Apply amplitude envelope
    float ampMod = ampEnv_.process();
    float vel    = (float)velocity_ / 127.0f;

    float sample = filtered * ampMod * vel * 0.3f; // 0.3 = mix headroom

    outL += sample;
    outR += sample;
}
