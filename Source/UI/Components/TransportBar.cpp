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

    // ERROR 6 FIX: wire play/stop buttons to the processor
    playBtn_.onClick = [this]()
    {
        isPlaying_ = true;
        processor_.setPlayingOverride(true);
    };
    stopBtn_.onClick = [this]()
    {
        isPlaying_ = false;
        processor_.setPlayingOverride(false);
    };

    startTimerHz(30);
}

TransportBar::~TransportBar()
{
    stopTimer();
}

void TransportBar::timerCallback()
{
    // ERROR 6 FIX: read real values from the processor
    peakL_       = processor_.getAudioEngine().getMasterPeakL();
    peakR_       = processor_.getAudioEngine().getMasterPeakR();
    positionSecs_= processor_.getPositionSeconds();
    isPlaying_   = processor_.isPlaying();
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
    // ERROR 6 FIX: real timecode from positionSecs_
    const int totalSecs  = (int)positionSecs_;
    const int minutes    = totalSecs / 60;
    const int seconds    = totalSecs % 60;
    const int centis     = (int)((positionSecs_ - (double)totalSecs) * 100.0);
    const juce::String tc = juce::String::formatted("%02d:%02d:%02d", minutes, seconds, centis);
    g.setColour(isPlaying_ ? C::accent : C::textPrimary);
    g.drawText(tc, b, juce::Justification::centred, false);
}

void TransportBar::drawProgressBar(juce::Graphics& g, juce::Rectangle<int> b) const
{
    using C = NoctraLookAndFeel::Colours;
    g.setColour(juce::Colour(0xFF1E1035));
    g.fillRoundedRectangle(b.toFloat(), 4.0f);

    // ERROR 6 FIX: real progress — position within a 2-bar loop at current BPM
    const double bpm        = processor_.getBpm();
    const double barSecs    = (60.0 / bpm) * 4.0;  // 1 bar duration in seconds
    const double loopSecs   = barSecs * 2.0;        // 2-bar loop window
    const float  fraction   = (loopSecs > 0.0)
                                ? (float)std::fmod(positionSecs_, loopSecs) / (float)loopSecs
                                : 0.0f;

    if (fraction > 0.0f)
    {
        g.setColour(C::accent.withAlpha(0.5f));
        g.fillRoundedRectangle((float)b.getX(), (float)b.getY(),
                                (float)b.getWidth() * fraction, (float)b.getHeight(), 4.0f);
    }

    // Playhead line
    const int headX = b.getX() + (int)((float)b.getWidth() * fraction);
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

    // ERROR 6 FIX: real stereo VU — L on first 4 bars, R on last 4
    const float pL = juce::jlimit(0.0f, 1.0f, peakL_);
    const float pR = juce::jlimit(0.0f, 1.0f, peakR_);
    float levels[8] = { pL, pL * 0.95f, pL * 0.85f, pL * 0.70f,
                         pR, pR * 0.95f, pR * 0.85f, pR * 0.70f };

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
