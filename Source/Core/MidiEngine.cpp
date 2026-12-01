#include "MidiEngine.h"
#include "AudioEngine.h"
#include "../Synth/SynthEngine.h"
#include "../Drums/DrumEngine.h"
#include <cmath>

MidiEngine::MidiEngine(AudioEngine& engine)
    : audioEngine_(engine)
{
}

void MidiEngine::prepare(double /*sampleRate*/, int /*blockSize*/)
{
    pitchBendSemitones_.store(0.0f);
    modWheel_.store(0.0f);
}

void MidiEngine::processBlock(juce::MidiBuffer& midiBuffer, int /*numSamples*/)
{
    for (const auto meta : midiBuffer)
    {
        const auto msg = meta.getMessage();
        const int  ts  = meta.samplePosition;
        const int  ch  = msg.getChannel();

        if (msg.isNoteOn())
            handleNoteOn(ch, msg.getNoteNumber(), msg.getVelocity(), ts);
        else if (msg.isNoteOff())
            handleNoteOff(ch, msg.getNoteNumber(), ts);
        else if (msg.isController())
            handleCC(ch, msg.getControllerNumber(), msg.getControllerValue());
        else if (msg.isPitchWheel())
            handlePitchBend(ch, msg.getPitchWheelValue() & 0x7F,
                            (msg.getPitchWheelValue() >> 7) & 0x7F);
    }
}

void MidiEngine::handleNoteOn(int ch, int note, int velocity, int sampleOffset)
{
    if (ch == 10) // drums (GM standard)
    {
        audioEngine_.getDrumEngine().noteOn(note, velocity, sampleOffset);
    }
    else
    {
        float hz = midiNoteToHz(note, pitchBendSemitones_.load());
        audioEngine_.getSynthEngine().noteOn(note, velocity, hz, sampleOffset);
    }
}

void MidiEngine::handleNoteOff(int ch, int note, int sampleOffset)
{
    if (ch == 10)
        audioEngine_.getDrumEngine().noteOff(note, sampleOffset);
    else
        audioEngine_.getSynthEngine().noteOff(note, sampleOffset);
}

void MidiEngine::handleCC(int /*ch*/, int cc, int value)
{
    if (cc == 1) // mod wheel
        modWheel_.store(value / 127.0f);
    else if (cc == 7) // volume
        { /* route to mixer */ }
    else if (cc == 10) // pan
        { /* route to mixer */ }
    else if (cc == 123 || cc == 120) // all notes off / all sound off
    {
        audioEngine_.getSynthEngine().allNotesOff();
        audioEngine_.getDrumEngine().allNotesOff();
    }
}

void MidiEngine::handlePitchBend(int /*ch*/, int lsb, int msb)
{
    int raw = (msb << 7) | lsb;          // 0–16383, 8192 = centre
    float norm = (raw - 8192) / 8192.0f; // -1 .. +1
    pitchBendSemitones_.store(norm * pitchBendRange_);
}

float MidiEngine::midiNoteToHz(int note, float pitchBendSemitones)
{
    return 440.0f * std::pow(2.0f, (note - 69 + pitchBendSemitones) / 12.0f);
}
