#include "TopBar.h"
#include "Core/NoctraProcessor.h"
#include "Core/StateManager.h"
#include "../LookAndFeel/NoctraLookAndFeel.h"

TopBar::TopBar(NoctraProcessor& processor)
    : processor_(processor)
{
    using C = NoctraLookAndFeel::Colours;

    // Style navigation buttons
    auto styleBtn = [&](juce::TextButton& b)
    {
        b.setColour(juce::TextButton::buttonColourId,   juce::Colour(0xFF1A0C30));
        b.setColour(juce::TextButton::buttonOnColourId, C::accent);
        b.setColour(juce::TextButton::textColourOffId,  C::textSecondary);
        b.setColour(juce::TextButton::textColourOnId,   C::textPrimary);
        addAndMakeVisible(b);
    };

    styleBtn(prevPresetBtn_);
    styleBtn(nextPresetBtn_);
    styleBtn(saveBtn_);

    presetNameLabel_.setFont(NoctraLookAndFeel::getDefaultFont(13.0f));
    presetNameLabel_.setColour(juce::Label::textColourId,            C::textPrimary);
    presetNameLabel_.setColour(juce::Label::backgroundColourId,      juce::Colour(0xFF1A0C30));
    presetNameLabel_.setJustificationType(juce::Justification::centred);
    presetNameLabel_.setText("Dark Passion", juce::dontSendNotification);
    addAndMakeVisible(presetNameLabel_);

    startTimer(500);
}

TopBar::~TopBar()
{
    stopTimer();
}

void TopBar::timerCallback()
{
    // BPM
    auto bpm = processor_.getBpm();
    bpmText_ = juce::String(bpm, 2) + " BPM";
    // Key
    keyText_ = processor_.getCurrentKey();
    if (keyText_.isEmpty()) keyText_ = "F Minor";
    // Preset
    auto presetName = processor_.getStateManager().getCurrentPresetName();
    if (presetName.isNotEmpty())
        presetNameLabel_.setText(presetName, juce::dontSendNotification);
    repaint();
}

void TopBar::paint(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    // Background gradient
    juce::ColourGradient bg(juce::Colour(0xFF160830), 0.0f, 0.0f,
                            juce::Colour(0xFF0D0520), 0.0f, (float)getHeight(), false);
    g.setGradientFill(bg);
    g.fillAll();

    // Bottom border
    g.setColour(C::border);
    g.drawLine(0.0f, (float)getHeight() - 1.0f,
               (float)getWidth(), (float)getHeight() - 1.0f, 1.5f);

    const int cy = getHeight() / 2;

    // ─── NOCTRA logo (left) ───────────────────────────────────────────
    g.setFont(NoctraLookAndFeel::getHeadingFont(26.0f).boldened());
    g.setColour(C::accent);
    g.drawText("NOCTRA", 20, cy - 20, 140, 28, juce::Justification::centredLeft, false);

    g.setFont(NoctraLookAndFeel::getDefaultFont(8.5f));
    g.setColour(C::textSecondary);
    g.drawText("ALL-IN-ONE BEAT PRODUCTION SYSTEM",
               20, cy + 10, 220, 14, juce::Justification::centredLeft, false);

    // ─── BPM block ────────────────────────────────────────────────────
    const int bpmX = getWidth() - 480;

    // Clock icon placeholder
    g.setColour(C::textSecondary);
    g.drawEllipse((float)bpmX, (float)(cy - 8), 16.0f, 16.0f, 1.5f);
    g.drawLine((float)(bpmX + 8), (float)(cy - 4), (float)(bpmX + 8), (float)(cy + 2), 1.5f);
    g.drawLine((float)(bpmX + 8), (float)(cy + 2), (float)(bpmX + 12), (float)(cy + 2), 1.5f);

    g.setFont(NoctraLookAndFeel::getHeadingFont(14.0f));
    g.setColour(C::textPrimary);
    g.drawText(bpmText_, bpmX + 22, cy - 10, 130, 20,
               juce::Justification::centredLeft, false);

    // ─── Key block ────────────────────────────────────────────────────
    const int keyX = bpmX + 160;

    // Key icon (small musical note)
    g.setColour(C::textSecondary);
    g.fillEllipse((float)keyX, (float)(cy - 2), 8.0f, 6.0f);
    g.fillRect((float)(keyX + 6), (float)(cy - 10), 2.0f, 12.0f);

    g.setFont(NoctraLookAndFeel::getDefaultFont(13.0f));
    g.setColour(C::textPrimary);
    g.drawText(keyText_, keyX + 14, cy - 10, 100, 20,
               juce::Justification::centredLeft, false);

    // ─── CPU bar ──────────────────────────────────────────────────────
    const int cpuX = keyX + 120;
    const int cpuBarW = 80;
    const int cpuBarH = 8;

    g.setFont(NoctraLookAndFeel::getDefaultFont(9.0f));
    g.setColour(C::textDim);
    g.drawText("CPU", cpuX, cy - 4, 28, 10, juce::Justification::centredLeft, false);

    juce::Rectangle<float> cpuBg((float)(cpuX + 32), (float)(cy - 4),
                                  (float)cpuBarW, (float)cpuBarH);
    g.setColour(juce::Colour(0xFF1E1035));
    g.fillRoundedRectangle(cpuBg, 3.0f);

    float cpuFill = juce::jlimit(0.0f, 1.0f, cpuPercent_ / 100.0f);
    juce::Colour cpuColor = cpuPercent_ < 60.0f ? C::meterGreen
                          : cpuPercent_ < 85.0f ? C::meterYellow
                                                : C::meterRed;
    g.setColour(cpuColor);
    g.fillRoundedRectangle(cpuBg.getX(), cpuBg.getY(),
                           cpuBg.getWidth() * cpuFill, cpuBg.getHeight(), 3.0f);

    g.setColour(C::textDim);
    g.drawText(juce::String((int)cpuPercent_) + "%",
               cpuX + 32, cy + 6, 40, 10, juce::Justification::centredLeft, false);

    // ─── Settings gear ────────────────────────────────────────────────
    const int gearX = getWidth() - 36;
    g.setColour(C::textSecondary);
    g.drawEllipse((float)gearX, (float)(cy - 10), 20.0f, 20.0f, 2.0f);
    // Gear teeth (8 small lines around)
    for (int i = 0; i < 8; ++i)
    {
        float angle = (float)i * juce::MathConstants<float>::twoPi / 8.0f;
        float r1 = 10.0f, r2 = 13.0f;
        float gx = gearX + 10.0f;
        float gy = (float)cy;
        g.drawLine(gx + r1 * std::cos(angle), gy + r1 * std::sin(angle),
                   gx + r2 * std::cos(angle), gy + r2 * std::sin(angle), 2.0f);
    }
}

void TopBar::resized()
{
    const int cy = getHeight() / 2;
    const int btnH = 28;
    const int btnY = cy - btnH / 2;

    // Preset area: starts after logo area
    const int presetAreaX = getWidth() / 2 - 130;
    prevPresetBtn_ .setBounds(presetAreaX,          btnY, 28, btnH);
    presetNameLabel_.setBounds(presetAreaX + 32,    btnY, 160, btnH);
    nextPresetBtn_ .setBounds(presetAreaX + 196,    btnY, 28, btnH);
    saveBtn_       .setBounds(presetAreaX + 230,    btnY, 28, btnH);
}
