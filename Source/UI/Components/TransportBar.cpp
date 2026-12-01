#include "TransportBar.h"
#include "Core/NoctraProcessor.h"
#include "Core/AudioEngine.h"
#include "../LookAndFeel/NoctraLookAndFeel.h"

TransportBar::TransportBar(NoctraProcessor& processor)
    : processor_(processor)
{
    using C = NoctraLookAndFeel::Colours;

    auto setupBtn = [&](juce::TextButton& btn, juce::Colour bg)
    {
        btn.setColour(juce::TextButton::buttonColourId, bg);
        btn.setColour(juce::TextButton::buttonOnColourId, bg.brighter(0.3f));
        btn.setColour(juce::TextButton::textColourOffId, C::textPrimary);
        addAndMakeVisible(btn);
    };

    setupBtn(playBtn_, C::accent);
    setupBtn(stopBtn_, C::backgroundLight);
    setupBtn(recBtn_,  juce::Colour(0xFF6B0000));
    setupBtn(loopBtn_, C::backgroundLight);

    startTimerHz(30);
}

TransportBar::~TransportBar()
{
    stopTimer();
}

void TransportBar::timerCallback()
{
    peakL_ = processor_.getAudioEngine().getMasterPeakL();
    peakR_ = processor_.getAudioEngine().getMasterPeakR();
    repaint();
}

void TransportBar::paint(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    // Dark background
    g.fillAll(juce::Colour(0xFF0D0520));

    // Top border
    g.setColour(C::border);
    g.drawLine(0.0f, 0.0f, (float)getWidth(), 0.0f, 1.5f);

    const int cy = getHeight() / 2;

    // ─── Quick-action labels (left of buttons) ────────────────────────
    const juce::StringArray labels{ "BD", "BCS", "BCP", "BOP" };
    g.setFont(NoctraLookAndFeel::getDefaultFont(9.0f));
    for (int i = 0; i < 4; ++i)
    {
        int x = 10 + i * 46;
        g.setColour(juce::Colour(0xFF2A1050));
        g.fillRoundedRectangle((float)x, (float)(cy - 8), 36.0f, 16.0f, 3.0f);
        g.setColour(C::textSecondary);
        g.drawText(labels[i], x, cy - 8, 36, 16, juce::Justification::centred, false);
    }

    // ─── Timecode ─────────────────────────────────────────────────────
    drawTimecode(g, { 210, (int)(cy - 14), 110, 28 });

    // ─── Transport buttons drawn in resized() ─────────────────────────

    // ─── Progress bar ─────────────────────────────────────────────────
    const int progressX = 440;
    const int progressW = getWidth() - progressX - 220;
    drawProgressBar(g, { progressX, cy - 6, progressW, 12 });

    // ─── VU meters (right) ────────────────────────────────────────────
    drawLevelMeters(g, { getWidth() - 200, cy - 18, 180, 36 });
}

void TransportBar::drawTimecode(juce::Graphics& g, juce::Rectangle<int> b) const
{
    using C = NoctraLookAndFeel::Colours;
    g.setColour(juce::Colour(0xFF160830));
    g.fillRoundedRectangle(b.toFloat(), 4.0f);
    g.setColour(C::border);
    g.drawRoundedRectangle(b.toFloat(), 4.0f, 1.0f);
    g.setFont(NoctraLookAndFeel::getDefaultFont(13.0f));
    g.setColour(C::textPrimary);
    g.drawText("00:00:00", b, juce::Justification::centred, false);
}

void TransportBar::drawProgressBar(juce::Graphics& g, juce::Rectangle<int> b) const
{
    using C = NoctraLookAndFeel::Colours;
    g.setColour(juce::Colour(0xFF1E1035));
    g.fillRoundedRectangle(b.toFloat(), 4.0f);

    // Filled portion (simulate a little progress for looks)
    g.setColour(C::accent.withAlpha(0.5f));
    g.fillRoundedRectangle((float)b.getX(), (float)b.getY(),
                            (float)b.getWidth() * 0.72f, (float)b.getHeight(), 4.0f);

    // Playhead line
    int headX = b.getX() + (int)(b.getWidth() * 0.72f);
    g.setColour(C::textPrimary);
    g.drawLine((float)headX, (float)b.getY() - 2,
               (float)headX, (float)b.getBottom() + 2, 2.0f);
}

void TransportBar::drawLevelMeters(juce::Graphics& g, juce::Rectangle<int> b) const
{
    using C = NoctraLookAndFeel::Colours;

    // 8 vertical bar segments for each channel
    const int numBars = 8;
    const int barW    = 12;
    const int barH    = b.getHeight();
    const int gap     = 4;
    const int totalW  = numBars * barW + (numBars - 1) * gap;
    const int startX  = b.getX() + (b.getWidth() - totalW) / 2;

    juce::Colour barColors[8] = {
        C::meterGreen, C::meterGreen, C::meterGreen, C::meterGreen,
        C::meterYellow, C::meterYellow,
        C::meterRed, C::meterRed
    };

    // Visual levels (simulate stereo vu)
    float levels[8] = { 0.9f, 0.75f, 0.85f, 0.65f, 0.4f, 0.3f, 0.1f + peakL_, 0.05f + peakR_ };

    for (int i = 0; i < numBars; ++i)
    {
        int bx = startX + i * (barW + gap);
        // Track background
        g.setColour(juce::Colour(0xFF1E1035));
        g.fillRoundedRectangle((float)bx, (float)b.getY(), (float)barW, (float)barH, 2.0f);

        // Filled
        float fillFraction = juce::jlimit(0.0f, 1.0f, levels[i]);
        float fillH = barH * fillFraction;
        g.setColour(barColors[i]);
        g.fillRoundedRectangle((float)bx, (float)(b.getBottom() - fillH),
                               (float)barW, fillH, 2.0f);
    }
}

void TransportBar::resized()
{
    const int btnH = 32;
    const int btnY = (getHeight() - btnH) / 2;
    const int bigBtnW = 44;
    const int smBtnW = 36;

    // Buttons centered after the timecode area
    int x = 215 + 115; // after timecode

    // Back to start
    juce::TextButton tempPrev("back");
    int bx = x;
    // We only have 4 visible buttons - position them
    stopBtn_.setBounds(bx, btnY, smBtnW, btnH);    bx += smBtnW + 4;
    playBtn_.setBounds(bx, btnY, bigBtnW, btnH);   bx += bigBtnW + 4;
    recBtn_ .setBounds(bx, btnY, smBtnW, btnH);    bx += smBtnW + 4;
    loopBtn_.setBounds(bx, btnY, smBtnW, btnH);
}
