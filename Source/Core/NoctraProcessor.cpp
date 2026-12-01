#include "NoctraProcessor.h"
#include "NoctraEditor.h"

// ─── Plugin entry point (required by JUCE) ────────────────────────────────────
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NoctraProcessor();
}

// ─── Parameter layout ─────────────────────────────────────────────────────────
static juce::NormalisableRange<float> logHz(float min, float max)
{
    return { min, max, [](float s, float e, float v) { return s * std::pow(e / s, v); },
                       [](float s, float e, float v) { return std::log(v / s) / std::log(e / s); },
                       [](float /*s*/, float /*e*/, float v) { return v; } };
}

juce::AudioProcessorValueTreeState::ParameterLayout
NoctraProcessor::createParameterLayout()
{
    using namespace ParamID;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    auto addFloat = [&](const juce::String& id,
                        const juce::String& name,
                        float min, float max,
                        float def,
                        const juce::String& suffix = {})
    {
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            id, name, juce::NormalisableRange<float>(min, max), def,
            juce::AudioParameterFloatAttributes().withLabel(suffix)));
    };

    auto addInt = [&](const juce::String& id,
                      const juce::String& name,
                      int min, int max, int def)
    {
        params.push_back(std::make_unique<juce::AudioParameterInt>(id, name, min, max, def));
    };

    auto addBool = [&](const juce::String& id, const juce::String& name, bool def)
    {
        params.push_back(std::make_unique<juce::AudioParameterBool>(id, name, def));
    };

    // ── Global ────────────────────────────────────────────────────────────
    addFloat(MasterVolume, "Master Volume", 0.0f, 1.0f, 0.8f, " dB");
    addFloat(MasterPan,    "Master Pan",   -1.0f, 1.0f, 0.0f);

    // ── Osc 1 ────────────────────────────────────────────────────────────
    addInt  (Osc1Wave,    "Osc1 Wave",    0, 4, 1);        // 0=Sine 1=Saw 2=Sq 3=Tri 4=Noise
    addInt  (Osc1Tune,    "Osc1 Tune",  -24, 24, 0);       // semitones
    addFloat(Osc1Fine,    "Osc1 Fine", -100.0f, 100.0f, 0.0f, " ct");
    addFloat(Osc1Level,   "Osc1 Level",   0.0f, 1.0f, 1.0f);
    addFloat(Osc1Pan,     "Osc1 Pan",    -1.0f, 1.0f, 0.0f);
    addFloat(Osc1PulseWidth, "Osc1 PW",  0.05f, 0.95f, 0.5f);
    addInt  (Osc1Unison,  "Osc1 Unison", 1, 8, 1);
    addFloat(Osc1UnisonDetune, "Osc1 Unison Detune", 0.0f, 100.0f, 10.0f, " ct");

    // ── Osc 2 ────────────────────────────────────────────────────────────
    addInt  (Osc2Wave,  "Osc2 Wave",    0, 4, 0);
    addInt  (Osc2Tune,  "Osc2 Tune",  -24, 24, 0);
    addFloat(Osc2Fine,  "Osc2 Fine", -100.0f, 100.0f, 0.0f, " ct");
    addFloat(Osc2Level, "Osc2 Level",   0.0f, 1.0f, 0.0f);
    addFloat(Osc2Pan,   "Osc2 Pan",    -1.0f, 1.0f, 0.0f);
    addFloat(Osc2PulseWidth, "Osc2 PW", 0.05f, 0.95f, 0.5f);

    // ── Sub / Noise ──────────────────────────────────────────────────────
    addFloat(SubOscLevel,  "Sub Level",  0.0f, 1.0f, 0.0f);
    addInt  (SubOscOctave, "Sub Octave",-2, 0, -1);
    addFloat(NoiseLevel,   "Noise Level",0.0f, 1.0f, 0.0f);

    // ── Filter ───────────────────────────────────────────────────────────
    addInt  (FilterType,      "Filter Type",    0, 3, 0);  // 0=LP 1=HP 2=BP 3=Notch
    addFloat(FilterCutoff,    "Filter Cutoff", 20.0f, 20000.0f, 8000.0f, " Hz");
    addFloat(FilterResonance, "Filter Res",     0.0f,     1.0f,    0.0f);
    addFloat(FilterDrive,     "Filter Drive",   0.0f,     1.0f,    0.0f);
    addFloat(FilterKeytrack,  "Keytrack",       0.0f,     1.0f,    0.0f);
    addFloat(FilterEnvAmt,    "Filter Env Amt",-1.0f,     1.0f,    0.0f);

    // ── Amp Envelope ─────────────────────────────────────────────────────
    addFloat(AmpAttack,  "Amp Attack",   0.001f, 10.0f, 0.01f,  " s");
    addFloat(AmpDecay,   "Amp Decay",    0.001f, 10.0f, 0.1f,   " s");
    addFloat(AmpSustain, "Amp Sustain",  0.0f,   1.0f,  0.7f);
    addFloat(AmpRelease, "Amp Release",  0.001f, 10.0f, 0.3f,   " s");

    // ── Filter Envelope ───────────────────────────────────────────────────
    addFloat(FilterAttack,  "Flt Attack",  0.001f, 10.0f, 0.05f,  " s");
    addFloat(FilterDecay,   "Flt Decay",   0.001f, 10.0f, 0.3f,   " s");
    addFloat(FilterSustain, "Flt Sustain", 0.0f,   1.0f,  0.0f);
    addFloat(FilterRelease, "Flt Release", 0.001f, 10.0f, 0.2f,   " s");

    // ── LFO 1 ────────────────────────────────────────────────────────────
    addInt  (Lfo1Wave,  "LFO1 Wave",   0, 4, 0);
    addFloat(Lfo1Rate,  "LFO1 Rate",   0.01f, 20.0f, 1.0f, " Hz");
    addFloat(Lfo1Depth, "LFO1 Depth",  0.0f, 1.0f, 0.0f);
    addBool (Lfo1Sync,  "LFO1 Sync",   false);
    addInt  (Lfo1Dest,  "LFO1 Dest",   0, 7, 0);

    // ── LFO 2 ────────────────────────────────────────────────────────────
    addInt  (Lfo2Wave,  "LFO2 Wave",   0, 4, 0);
    addFloat(Lfo2Rate,  "LFO2 Rate",   0.01f, 20.0f, 2.0f, " Hz");
    addFloat(Lfo2Depth, "LFO2 Depth",  0.0f, 1.0f, 0.0f);
    addBool (Lfo2Sync,  "LFO2 Sync",   false);
    addInt  (Lfo2Dest,  "LFO2 Dest",   0, 7, 0);

    // ── Synth voice ───────────────────────────────────────────────────────
    addBool (SynthPolyMono,  "Poly/Mono",  true);
    addBool (SynthGlide,     "Glide",      false);
    addFloat(SynthGlideTime, "Glide Time", 0.01f, 2.0f, 0.1f, " s");
    addInt  (SynthPitchBend, "Pitch Bend", 1, 24, 2);

    // ── Drum machine ─────────────────────────────────────────────────────
    addFloat(DrumSwing,     "Drum Swing",     0.0f, 1.0f, 0.0f);
    addInt  (DrumStepCount, "Drum Steps",     8, 64, 16);
    addFloat(DrumHumanize,  "Drum Humanize",  0.0f, 1.0f, 0.0f);

    // ── Beat DNA ─────────────────────────────────────────────────────────
    addFloat(DNAMood,      "DNA Mood",        0.0f, 1.0f, 0.1f);
    addFloat(DNAEnergy,    "DNA Energy",      0.0f, 1.0f, 0.85f);
    addFloat(DNADarkness,  "DNA Darkness",    0.0f, 1.0f, 0.8f);
    addFloat(DNAAggression,"DNA Aggression",  0.0f, 1.0f, 0.6f);
    addFloat(DNAMelody,    "DNA Melody",      0.0f, 1.0f, 0.7f);
    addFloat(DNARhythm,    "DNA Rhythm",      0.0f, 1.0f, 0.75f);
    addFloat(DNAGroove,    "DNA Groove",      0.0f, 1.0f, 0.65f);
    addFloat(DNADensity,   "DNA Density",     0.0f, 1.0f, 0.5f);
    addFloat(DNASpace,     "DNA Space",       0.0f, 1.0f, 0.6f);
    addFloat(DNAAtmosphere,"DNA Atmosphere",  0.0f, 1.0f, 0.5f);
    addFloat(DNATension,   "DNA Tension",     0.0f, 1.0f, 0.4f);
    addFloat(DNAOrganic,   "DNA Organic",     0.0f, 1.0f, 0.3f);
    addFloat(DNAModern,    "DNA Modern",      0.0f, 1.0f, 0.8f);
    addFloat(DNAEmotion,   "DNA Emotion",     0.0f, 1.0f, 0.6f);

    // ── FX ───────────────────────────────────────────────────────────────
    addFloat(ReverbWet,     "Reverb Wet",      0.0f, 1.0f, 0.1f);
    addFloat(ReverbSize,    "Reverb Size",      0.0f, 1.0f, 0.5f);
    addFloat(ReverbDamp,    "Reverb Damp",      0.0f, 1.0f, 0.5f);
    addFloat(ReverbPredelay,"Reverb Pre-Delay", 0.0f, 0.1f, 0.0f, " s");

    addFloat(DelayWet,      "Delay Wet",       0.0f,  1.0f,  0.0f);
    addFloat(DelayTime,     "Delay Time",       0.01f, 2.0f,  0.25f, " s");
    addFloat(DelayFeedback, "Delay Feedback",   0.0f,  0.95f, 0.3f);
    addBool (DelaySync,     "Delay Sync",       true);
    addBool (DelayPingPong, "Delay Ping-Pong",  false);

    // ── Master bus ────────────────────────────────────────────────────────
    addFloat(MasterEQLow,  "Master EQ Low",  -12.0f, 12.0f, 0.0f, " dB");
    addFloat(MasterEQMid,  "Master EQ Mid",  -12.0f, 12.0f, 0.0f, " dB");
    addFloat(MasterEQHigh, "Master EQ High", -12.0f, 12.0f, 0.0f, " dB");
    addFloat(MasterLimit,  "Master Limiter",  -6.0f,  0.0f, -0.3f," dB");
    addFloat(MasterWidth,  "Master Width",    0.0f,   2.0f,  1.0f);

    // ── Mixer — per-channel volume / pan ──────────────────────────────────
    // ERROR 7 FIX: real per-channel params (were wrongly aliased to master/drum params)
    addFloat("mix_synth_vol",   "Synth Volume",   0.0f, 2.0f, 1.0f);
    addFloat("mix_synth_pan",   "Synth Pan",     -1.0f, 1.0f, 0.0f);
    addFloat("mix_sampler_vol", "Sampler Volume", 0.0f, 2.0f, 1.0f);
    addFloat("mix_sampler_pan", "Sampler Pan",   -1.0f, 1.0f, 0.0f);
    addFloat("mix_drums_vol",   "Drums Volume",   0.0f, 2.0f, 1.0f);
    addFloat("mix_drums_pan",   "Drums Pan",     -1.0f, 1.0f, 0.0f);

    return { params.begin(), params.end() };
}

// ─── Constructor / Destructor ─────────────────────────────────────────────────
NoctraProcessor::NoctraProcessor()
    : AudioProcessor(BusesProperties()
                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts_(*this, nullptr, "NOCTRA_PARAMS", createParameterLayout()),
      audioEngine_(*this),
      midiEngine_(audioEngine_),
      stateManager_(*this)
{
    apvts_.addParameterListener(ParamID::MasterVolume, this);
    apvts_.addParameterListener(ParamID::FilterCutoff, this);

    // Load persisted user library paths on startup (message thread — ctor runs there)
    soundLibrary_.loadSettings();

    // Auto-scan NOCTRA factory samples bundled next to the plugin binary.
    // Convention: Resources/Samples/ sits in the same directory as the .vst3 bundle.
    // Falls back to common install locations if the canonical path doesn't exist.
    {
        auto pluginDir = juce::File::getSpecialLocation(
                             juce::File::currentApplicationFile)
                             .getParentDirectory();

        // Try canonical location first, then one level up (macOS bundle layout)
        juce::File factoryDir;
        for (auto candidate : { pluginDir.getChildFile("Resources/Samples"),
                                 pluginDir.getParentDirectory().getChildFile("Resources/Samples") })
        {
            if (candidate.isDirectory()) { factoryDir = candidate; break; }
        }

        if (factoryDir.isDirectory())
            soundLibrary_.scanFactoryLibrary(factoryDir);
    }
}

NoctraProcessor::~NoctraProcessor()
{
    apvts_.removeParameterListener(ParamID::MasterVolume, this);
    apvts_.removeParameterListener(ParamID::FilterCutoff, this);

    soundLibrary_.saveSettings();
}

// ─── Lifecycle ────────────────────────────────────────────────────────────────
void NoctraProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    audioEngine_.prepare(sampleRate, samplesPerBlock);
    midiEngine_ .prepare(sampleRate, samplesPerBlock);
    songBuilder_.prepare(sampleRate);
}

void NoctraProcessor::releaseResources()
{
    audioEngine_.releaseResources();
}

bool NoctraProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

// ─── processBlock ─────────────────────────────────────────────────────────────
void NoctraProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                   juce::MidiBuffer&         midi)
{
    juce::ScopedNoDenormals noDenormals;

    // Sync transport from host (single call per block).
    if (auto* ph = getPlayHead())
    {
        juce::AudioPlayHead::CurrentPositionInfo info;
        if (ph->getCurrentPosition(info))
        {
            bpm_.store            (info.bpm,           std::memory_order_relaxed);
            playing_.store        (info.isPlaying,      std::memory_order_relaxed);
            positionSeconds_.store(info.timeInSeconds,  std::memory_order_relaxed);

            // ── ERROR 1 FIX: propagate transport to AudioEngine each block ──
            audioEngine_.setTransportState(info.bpm, info.isPlaying);

            // Update song builder (bar-crossing detection, section-change events).
            songBuilder_.processBlock(info.ppqPosition, info.bpm,
                                      info.isPlaying, this);

            // ── PianoRoll → SynthEngine: inject noteOn/noteOff for active notes ──
            // ppqPosition is beats at start of block; we detect boundary crossings.
            schedulePianoRollNotes(midi, info.ppqPosition, info.bpm,
                                   info.isPlaying, buffer.getNumSamples());
        }
    }

    // Route MIDI first (audio thread).
    midiEngine_.processBlock(midi, buffer.getNumSamples());

    // Apply Beat DNA (reads APVTS, writes engine params — fast, no allocation).
    beatDNA_.process(this);

    // Run all DSP engines.
    audioEngine_.process(buffer, midi);
}

// ─── Editor ───────────────────────────────────────────────────────────────────
juce::AudioProcessorEditor* NoctraProcessor::createEditor()
{
    return new NoctraEditor(*this);
}

// ─── State ────────────────────────────────────────────────────────────────────
void NoctraProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    stateManager_.getStateInformation(destData);
}

void NoctraProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    stateManager_.setStateInformation(data, sizeInBytes);
}

// ─── Parameter changes ────────────────────────────────────────────────────────
void NoctraProcessor::parameterChanged(const juce::String& id, float value)
{
    // Route parameter changes to audio engine as needed.
    // Most parameters are read directly in the DSP via apvts_.getRawParameterValue.
    juce::ignoreUnused(id, value);
}

// ─── PianoRoll note scheduling (audio thread) ─────────────────────────────────
// Detects beat-boundary crossings each block and injects noteOn/noteOff messages
// into the MIDI buffer that flows into SynthEngine::process().
void NoctraProcessor::schedulePianoRollNotes(juce::MidiBuffer& midi,
                                              double ppqNow, double bpm,
                                              bool isPlaying, int numSamples)
{
    if (!isPlaying)
    {
        // Send noteOff for any notes still held — stop cleanly
        for (int note : activePianoNotes_)
            midi.addEvent(juce::MidiMessage::noteOff(1, note, (uint8_t)0), 0);
        activePianoNotes_.clear();
        lastPpqPosition_ = -1.0;
        return;
    }

    if (lastPpqPosition_ < 0.0)
        lastPpqPosition_ = ppqNow;  // first playing block — no crossings yet

    // End-of-block position in beats
    const double beatsPerSample = (bpm / 60.0) / getSampleRate();
    const double ppqEnd = ppqNow + beatsPerSample * (double)numSamples;

    // Snapshot the note list (brief lock — no allocation on this path
    // because the vector is pre-built on the message thread).
    const std::vector<PianoNote> notes = getPianoRollNotesCopy();

    for (const auto& n : notes)
    {
        const double endBeat = n.startBeat + n.lengthBeats;

        // noteOn: startBeat crossed into this block
        if (n.startBeat >= lastPpqPosition_ && n.startBeat < ppqEnd)
        {
            if (activePianoNotes_.find(n.pitch) == activePianoNotes_.end())
            {
                const int offset = juce::jlimit(
                    0, numSamples - 1,
                    (int)((n.startBeat - ppqNow) / beatsPerSample));
                midi.addEvent(
                    juce::MidiMessage::noteOn(1, n.pitch, (uint8_t)n.velocity),
                    offset);
                activePianoNotes_.insert(n.pitch);
            }
        }

        // noteOff: endBeat crossed into this block
        if (endBeat >= lastPpqPosition_ && endBeat < ppqEnd)
        {
            const int offset = juce::jlimit(
                0, numSamples - 1,
                (int)((endBeat - ppqNow) / beatsPerSample));
            midi.addEvent(
                juce::MidiMessage::noteOff(1, n.pitch, (uint8_t)0),
                offset);
            activePianoNotes_.erase(n.pitch);
        }
    }

    lastPpqPosition_ = ppqEnd;
}
