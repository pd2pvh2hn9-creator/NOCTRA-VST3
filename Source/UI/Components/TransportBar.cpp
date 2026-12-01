#include "TransportBar.h"
#include "../../Core/NoctraProcessor.h"
#include "../../Core/AudioEngine.h"
#include "../LookAndFeel/NoctraLookAndFeel.h"

TransportBar::TransportBar(NoctraProcessor& processor)
    : processor_(processor)
{
    using C = NoctraLookAndFeel::Colours;

    auto setupBtn = [&](juce::TextButton& btn, juce::Colour bg)
    {
        btn.setColour(juce::TextButton::buttonColourId, bg);
        btn.setColour(juce::TextButton::buttonOnColourId, bg.brighter(0.3f));
        addAndMakeVisible(btn);
    };

    setupBtn(playBtn_, C::accent);
    setupBtn(stopBtn_, C::backgroundLight);
    setupBtn(recBtn_,  juce::Colour(0xFF8B0000));
    setupBtn(loopBtn_, C::backgroundLight);

    playBtn_.onClick = [this]
    {
        // In plugin mode, transport is controlled by the DAW host.
        // Standalone mode: toggle playback here.
        // For now, button is display-only in plugin mode.
    };

    stopBtn_.onClick = [this] { };

    startTimerHz(30); // 30fps for meters
}

TransportBar::~TransportBar()
{
    stopTimer();
}

void TransportBar::timerCallback()
{
    // Pull meter data from AudioEngine
    peakL_ = processor_.getAudioEngine().getMasterPeakL();
    peakR_ = processor_.getAudioEngine().getMasterPeakR();

    // Update play button visual state
    const bool playing = processor_.isPlaying();
    playBtn_.setToggleState(playing, juce::dontSendNotification);

    repaint();
}

void TransportBar::paint(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    // Background
    g.fillAll(C::backgroundMid);

    // Top border
    g.setColour(C::border);
    g.drawLine(0.0f, 0.0f, (float)getWidth(), 0.0f, 1.0f);

    // Timecode (after buttons)
    drawTimecode(g, { 230, 10, 120, getHeight() - 20 });

    // Progress bar
    drawProgressBar(g, { 360, 14, getWidth() - 560, getHeight() - 28 });

    // Level meters
    drawLevelMeters(g, { getWidth() - 180, 8, 160, getHeight() - 16 });
}

void TransportBar::drawTimecode(juce::Graphics& g, juce::Rectangle<int> bounds) const
{
    using C = NoctraLookAndFeel::Colours;
    g.setColour(C::backgroundLight);
    g.fillRoundedRectangle(bounds.toFloat(), 4.0f);

    g.setFont(NoctraLookAndFeel::getDefaultFont(12.0f)
              .withTypefaceStyle("Regular"));
    g.setColour(C::textPrimary);
    g.drawText("00:00:00", bounds, juce::Justification::centred);
}

void TransportBar::drawProgressBar(juce::Graphics& g, juce::Rectangle<int> bounds) const
{
    using C = NoctraLookAndFeel::Colours;
    g.setColour(C::backgroundLight);
    g.fillRoundedRectangle(bounds.toFloat(), 3.0f);

    // Playhead — currently at 0
    g.setColour(C::accent.withAlpha(0.5f));
    g.fillRoundedRectangle(bounds.getX(), bounds.getY(), 2.0f, bounds.getHeight(), 1.0f);
}

void TransportBar::drawLevelMeters(juce::Graphics& g, juce::Rectangle<int> bounds) const
{
    using C = NoctraLookAndFeel::Colours;

    const int meterW = 12;
    const int gap    = 4;

    // L meter
    juce::Rectangle<int> lBounds(bounds.getX(), bounds.getY(), meterW, bounds.getHeight());
    juce::Rectangle<int> rBounds(bounds.getX() + meterW + gap, bounds.getY(), meterW, bounds.getHeight());

    auto drawMeter = [&](juce::Rectangle<int> mb, float peak)
    {
        g.setColour(C::backgroundLight);
        g.fillRoundedRectangle(mb.toFloat(), 2.0f);

        const float fillH = mb.getHeight() * juce::jlimit(0.0f, 1.0f, peak);
        const float fillY = mb.getBottom() - fillH;

        // Colour zones: green → yellow → red
        juce::Colour barCol = peak < 0.6f  ? C::meterGreen
                            : peak < 0.85f ? C::meterYellow
                                           : C::meterRed;
        g.setColour(barCol);
        g.fillRoundedRectangle((float)mb.getX(), fillY, (float)meterW, fillH, 2.0f);

        // Clip indicator
        if (peak >= 1.0f)
        {
            g.setColour(C::meterRed);
            g.fillRect(mb.getX(), mb.getY(), meterW, 4);
        }
    };

    drawMeter(lBounds, peakL_);
    drawMeter(rBounds, peakR_);

    // Labels
    g.setFont(NoctraLookAndFeel::getDefaultFont(9.0f));
    g.setColour(C::textDim);
    g.drawText("L", lBounds.getX(), bounds.getBottom() - 12,
               meterW, 11, juce::Justification::centred);
    g.drawText("R", rBounds.getX(), bounds.getBottom() - 12,
               meterW, 11, juce::Justification::centred);
}

void TransportBar::resized()
{
    const int y  = (getHeight() - 32) / 2;
    const int bw = 44;
    const int bh = 32;
    int x = 12;

    stopBtn_.setBounds(x, y, bw, bh);        x += bw + 4;
    playBtn_.setBounds(x, y, bw, bh);        x += bw + 4;
    recBtn_ .setBounds(x, y, bw, bh);        x += bw + 4;
    loopBtn_.setBounds(x, y, bw, bh);
}
