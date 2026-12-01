#include "StepGrid.h"
#include "Core/NoctraProcessor.h"
#include "UI/LookAndFeel/NoctraLookAndFeel.h"
#include "Drums/DrumEngine.h"

const char* StepGrid::kTrackNames[] = {
    "KICK","SNARE","HH CL","HH OP","PERC1","PERC2","PERC3","PERC4" };

StepGrid::StepGrid(NoctraProcessor& proc)
    : processor_(proc)
{
    setOpaque(false);
}

juce::Rectangle<int> StepGrid::cellBounds(int track, int step) const noexcept
{
    const int labelW = 60;
    const int pad    = 3;
    int cw = (getWidth() - labelW - pad * (kNumSteps + 1)) / kNumSteps;
    int ch = (getHeight() - pad * (kNumTracks + 1)) / kNumTracks;
    int x  = labelW + pad + step * (cw + pad);
    int y  = pad + track * (ch + pad);
    return { x, y, cw, ch };
}

void StepGrid::paint(juce::Graphics& g)
{
    auto& laf  = NoctraLookAndFeel::getInstance();
    auto& drum = processor_.getAudioEngine().getDrumEngine();
    auto& seq  = drum.getSequencer();

    g.fillAll(juce::Colour(0xFF0D0520));

    const int labelW = 60;
    const int pad    = 3;
    int ch = (getHeight() - pad * (kNumTracks + 1)) / kNumTracks;

    for (int t = 0; t < kNumTracks; ++t)
    {
        // Track label
        int y = pad + t * (ch + pad);
        g.setColour(NoctraLookAndFeel::Colours::textPrimary.withAlpha(0.7f));
        g.setFont(juce::Font(10.f, juce::Font::bold));
        g.drawText(kTrackNames[t], 2, y, labelW - 4, ch,
                   juce::Justification::centredLeft);

        for (int s = 0; s < kNumSteps; ++s)
        {
            auto cell = cellBounds(t, s);
            bool on   = seq.getTrack(t).getStep(s);
            bool playH = (s == activeStep_);

            juce::Colour bg;
            if (on && playH)       bg = NoctraLookAndFeel::Colours::accent.brighter(0.5f);
            else if (on)           bg = NoctraLookAndFeel::Colours::accent;
            else if (playH)        bg = NoctraLookAndFeel::Colours::accent.withAlpha(0.3f);
            else                   bg = juce::Colour(0xFF1E1030);

            g.setColour(bg);
            g.fillRoundedRectangle(cell.toFloat(), 3.f);

            // Group separator every 4 steps
            if (s % 4 == 0 && s > 0)
            {
                g.setColour(juce::Colour(0x30FFFFFF));
                g.drawLine((float)cell.getX() - 1.f, (float)y,
                           (float)cell.getX() - 1.f, (float)(y + ch));
            }
        }
    }
}

void StepGrid::resized() {}

void StepGrid::mouseDown(const juce::MouseEvent& e)
{
    auto& drum = processor_.getAudioEngine().getDrumEngine();
    auto& seq  = drum.getSequencer();

    for (int t = 0; t < kNumTracks; ++t)
    {
        for (int s = 0; s < kNumSteps; ++s)
        {
            if (cellBounds(t, s).contains(e.getPosition()))
            {
                bool current = seq.getTrack(t).getStep(s);
                seq.getTrack(t).setStep(s, !current);
                repaint();
                return;
            }
        }
    }
}

void StepGrid::setPlaybackStep(int step) noexcept
{
    if (activeStep_ != step)
    {
        activeStep_ = step;
        repaint();
    }
}
