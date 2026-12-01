#include "StepSequencer.h"

StepSequencer::StepSequencer()
{
    // Default track names and MIDI notes
    const int defaultNotes[kNumTracks] = { 36,38,42,46,39,41,43,45 };
    const char* defaultNames[kNumTracks] = {
        "Kick","Snare","HH Cl","HH Op","Perc1","Perc2","Perc3","Perc4" };

    for (int i = 0; i < kNumTracks; ++i)
    {
        tracks_[i].midiNote = defaultNotes[i];
        tracks_[i].name     = defaultNames[i];
    }
}

void StepSequencer::prepare(double sampleRate) noexcept
{
    sampleRate_ = sampleRate;
}

void StepSequencer::reset() noexcept
{
    stepAccumulator_ = 0.0;
    currentStep_     = 0;
    wasPlaying_      = false;
}

void StepSequencer::processBlock(int numSamples, double bpm, bool isPlaying,
                                 const StepCallback& callback) noexcept
{
    if (!isPlaying)
    {
        if (wasPlaying_) reset();
        wasPlaying_ = false;
        return;
    }
    wasPlaying_ = true;

    // Steps per beat = 4 (16th notes); samplesPerStep at current BPM
    // One beat = sampleRate * 60 / bpm; one 16th = that / 4
    const double samplesPerBeat = sampleRate_ * 60.0 / bpm;
    const double spStep = samplesPerBeat / 4.0; // 16th-note step length

    for (int s = 0; s < numSamples; ++s)
    {
        stepAccumulator_ += 1.0;

        // Swing: even steps are straight, odd steps are delayed
        double stepLen = spStep;
        if (swing_ > 0.0f && (currentStep_ & 1) == 0)
            stepLen = spStep * (1.0 + (double)swing_);
        else if (swing_ > 0.0f)
            stepLen = spStep * (1.0 - (double)swing_);

        if (stepAccumulator_ >= stepLen)
        {
            stepAccumulator_ -= stepLen;

            // Fire all tracks that have this step active
            for (int t = 0; t < kNumTracks; ++t)
            {
                if (tracks_[t].getStep(currentStep_))
                {
                    uint8_t vel = tracks_[t].getVelocity(currentStep_);
                    callback(s, t, vel);
                }
            }

            // Advance step
            int numSteps = tracks_[0].getNumSteps(); // all tracks share same length
            currentStep_ = (currentStep_ + 1) % numSteps;
        }
    }
}
