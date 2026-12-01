#pragma once
#include <JuceHeader.h>

// ─── All APVTS parameter IDs used by NOCTRA ──────────────────────────────────
// Add new IDs here; never hard-code strings in component code.

namespace ParamID
{
    // ── Global ───────────────────────────────────────────────────────────────
    inline constexpr auto MasterVolume     = "master_volume";
    inline constexpr auto MasterPan        = "master_pan";

    // ── Synth — Oscillators ───────────────────────────────────────────────────
    inline constexpr auto Osc1Wave        = "osc1_wave";
    inline constexpr auto Osc1Tune        = "osc1_tune";
    inline constexpr auto Osc1Fine        = "osc1_fine";
    inline constexpr auto Osc1Level       = "osc1_level";
    inline constexpr auto Osc1Pan         = "osc1_pan";
    inline constexpr auto Osc1PulseWidth  = "osc1_pw";
    inline constexpr auto Osc1Unison      = "osc1_unison";
    inline constexpr auto Osc1UnisonDetune= "osc1_unison_detune";

    inline constexpr auto Osc2Wave        = "osc2_wave";
    inline constexpr auto Osc2Tune        = "osc2_tune";
    inline constexpr auto Osc2Fine        = "osc2_fine";
    inline constexpr auto Osc2Level       = "osc2_level";
    inline constexpr auto Osc2Pan         = "osc2_pan";
    inline constexpr auto Osc2PulseWidth  = "osc2_pw";

    inline constexpr auto SubOscLevel     = "sub_level";
    inline constexpr auto SubOscOctave    = "sub_octave";
    inline constexpr auto NoiseLevel      = "noise_level";

    // ── Synth — Filter ────────────────────────────────────────────────────────
    inline constexpr auto FilterType      = "filter_type";
    inline constexpr auto FilterCutoff    = "filter_cutoff";
    inline constexpr auto FilterResonance = "filter_res";
    inline constexpr auto FilterDrive     = "filter_drive";
    inline constexpr auto FilterKeytrack  = "filter_keytrack";
    inline constexpr auto FilterEnvAmt    = "filter_env_amt";

    // ── Synth — Envelopes ────────────────────────────────────────────────────
    inline constexpr auto AmpAttack       = "amp_attack";
    inline constexpr auto AmpDecay        = "amp_decay";
    inline constexpr auto AmpSustain      = "amp_sustain";
    inline constexpr auto AmpRelease      = "amp_release";

    inline constexpr auto FilterAttack    = "flt_attack";
    inline constexpr auto FilterDecay     = "flt_decay";
    inline constexpr auto FilterSustain   = "flt_sustain";
    inline constexpr auto FilterRelease   = "flt_release";

    // ── Synth — LFO 1 ────────────────────────────────────────────────────────
    inline constexpr auto Lfo1Wave        = "lfo1_wave";
    inline constexpr auto Lfo1Rate        = "lfo1_rate";
    inline constexpr auto Lfo1Depth       = "lfo1_depth";
    inline constexpr auto Lfo1Sync        = "lfo1_sync";
    inline constexpr auto Lfo1Dest        = "lfo1_dest";

    // ── Synth — LFO 2 ────────────────────────────────────────────────────────
    inline constexpr auto Lfo2Wave        = "lfo2_wave";
    inline constexpr auto Lfo2Rate        = "lfo2_rate";
    inline constexpr auto Lfo2Depth       = "lfo2_depth";
    inline constexpr auto Lfo2Sync        = "lfo2_sync";
    inline constexpr auto Lfo2Dest        = "lfo2_dest";

    // ── Synth — Voice ────────────────────────────────────────────────────────
    inline constexpr auto SynthPolyMono   = "synth_poly";
    inline constexpr auto SynthGlide      = "synth_glide";
    inline constexpr auto SynthGlideTime  = "synth_glide_time";
    inline constexpr auto SynthPitchBend  = "synth_pitchbend";

    // ── Drum Machine ─────────────────────────────────────────────────────────
    inline constexpr auto DrumSwing       = "drum_swing";
    inline constexpr auto DrumStepCount   = "drum_steps";
    inline constexpr auto DrumHumanize    = "drum_humanize";

    // Per-track (prefix: "drum_trk{0..7}_")
    // drum_trk0_volume, drum_trk0_pan, drum_trk0_mute, drum_trk0_solo
    inline constexpr auto DrumTrackVolume = "_volume";
    inline constexpr auto DrumTrackPan    = "_pan";
    inline constexpr auto DrumTrackMute   = "_mute";
    inline constexpr auto DrumTrackSolo   = "_solo";

    // ── Beat DNA ─────────────────────────────────────────────────────────────
    inline constexpr auto DNAMood         = "dna_mood";
    inline constexpr auto DNAEnergy       = "dna_energy";
    inline constexpr auto DNADarkness     = "dna_darkness";
    inline constexpr auto DNAAggression   = "dna_aggression";
    inline constexpr auto DNAMelody       = "dna_melody";
    inline constexpr auto DNARhythm       = "dna_rhythm";
    inline constexpr auto DNAGroove       = "dna_groove";
    inline constexpr auto DNADensity      = "dna_density";
    inline constexpr auto DNASpace        = "dna_space";
    inline constexpr auto DNAAtmosphere   = "dna_atmosphere";
    inline constexpr auto DNATension      = "dna_tension";
    inline constexpr auto DNAOrganic      = "dna_organic";
    inline constexpr auto DNAModern       = "dna_modern";
    inline constexpr auto DNAEmotion      = "dna_emotion";

    // ── FX — Global Reverb ────────────────────────────────────────────────────
    inline constexpr auto ReverbWet       = "rev_wet";
    inline constexpr auto ReverbSize      = "rev_size";
    inline constexpr auto ReverbDamp      = "rev_damp";
    inline constexpr auto ReverbPredelay  = "rev_predelay";

    // ── FX — Global Delay ────────────────────────────────────────────────────
    inline constexpr auto DelayWet        = "dly_wet";
    inline constexpr auto DelayTime       = "dly_time";
    inline constexpr auto DelayFeedback   = "dly_feedback";
    inline constexpr auto DelaySync       = "dly_sync";
    inline constexpr auto DelayPingPong   = "dly_pingpong";

    // ── Mixer — Master ────────────────────────────────────────────────────────
    inline constexpr auto MasterEQLow     = "mstr_eq_low";
    inline constexpr auto MasterEQMid     = "mstr_eq_mid";
    inline constexpr auto MasterEQHigh    = "mstr_eq_high";
    inline constexpr auto MasterLimit     = "mstr_limit";
    inline constexpr auto MasterWidth     = "mstr_width";

    // ── Mixer — Channel volumes / pans ────────────────────────────────────────
    // ERROR 7 FIX: real APVTS IDs; must match NoctraProcessor::createParameterLayout()
    inline constexpr auto MixSynthVol     = "mix_synth_vol";
    inline constexpr auto MixSynthPan     = "mix_synth_pan";
    inline constexpr auto MixSamplerVol   = "mix_sampler_vol";
    inline constexpr auto MixSamplerPan   = "mix_sampler_pan";
    inline constexpr auto MixDrumsVol     = "mix_drums_vol";
    inline constexpr auto MixDrumsPan     = "mix_drums_pan";

    // ── Beat DNA — aliased to existing DNA parameters ────────────────────────
    inline constexpr auto DnaEnergy       = DNAEnergy;
    inline constexpr auto DnaDarkness     = DNADarkness;
    inline constexpr auto DnaComplexity   = DNADensity;
    inline constexpr auto DnaSwing        = DNAMood;    // DNAMood drives swing amount
    inline constexpr auto DnaBrightness   = DNAMelody;
    inline constexpr auto DnaBassWeight   = DNARhythm;
    inline constexpr auto DnaSpaceDepth   = DNASpace;
    inline constexpr auto DnaGroove       = DNAGroove;
    inline constexpr auto DnaTension      = DNATension;
    inline constexpr auto DnaRawness      = DNAAggression;
    inline constexpr auto DnaAtmosphere   = DNAAtmosphere;
    inline constexpr auto DnaRhythmicPush = DNAOrganic;
    inline constexpr auto DnaLfoIntensity = DNAModern;
    inline constexpr auto DnaStyleBlend   = DNAEmotion;

    // ── FX — aliased to match FXChain.cpp usage ───────────────────────────────
    inline constexpr auto FxReverbWet      = ReverbWet;
    inline constexpr auto FxReverbRoom     = ReverbSize;
    inline constexpr auto FxReverbDamp     = ReverbDamp;
    inline constexpr auto FxDelayTime      = DelayTime;
    inline constexpr auto FxDelayFeedback  = DelayFeedback;
    inline constexpr auto FxDelayWet       = DelayWet;

} // namespace ParamID
