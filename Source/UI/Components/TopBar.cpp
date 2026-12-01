#include "TopBar.h"
#include "../../Core/NoctraProcessor.h"
#include "../../Core/StateManager.h"
#include "../LookAndFeel/NoctraLookAndFeel.h"

TopBar::TopBar(NoctraProcessor& processor)
    : processor_(processor)
{
    using C = NoctraLookAndFeel::Colours;

    // ── Preset navigation ────────────────────────────────────────────────
    prevPresetBtn_.setColour(juce::TextButton::buttonColourId, C::backgroundLight);
    nextPresetBtn_.setColour(juce::TextButton::buttonColourId, C::backgroundLight);
    addAndMakeVisible(prevPresetBtn_);
    addAndMakeVisible(nextPresetBtn_);

    presetNameLabel_.setFont(NoctraLookAndFeel::getDefaultFont(13.0f));
    presetNameLabel_.setColour(juce::Label::textColourId, C::textPrimary);
    presetNameLabel_.setJustificationType(juce::Justification::centred);
    presetNameLabel_.setEditable(false);
    presetNameLabel_.setText(processor_.getStateManager().getCurrentPresetName(),
                             juce::dontSendNotification);
    addAndMakeVisible(presetNameLabel_);

    // ── BPM ──────────────────────────────────────────────────────────────
    bpmLabel_.setFont(NoctraLookAndFeel::getHeadingFont(14.0f));
    bpmLabel_.setColour(juce::Label::textColourId, C::textPrimary);
    bpmLabel_.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(bpmLabel_);

    // ── Key ──────────────────────────────────────────────────────────────
    keyLabel_.setFont(NoctraLookAndFeel::getDefaultFont(13.0f));
    keyLabel_.setColour(juce::Label::textColourId, C::textSecondary);
    keyLabel_.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(keyLabel_);

    // Update every 100ms
    startTimer(100);
}

TopBar::~TopBar()
{
    stopTimer();
}

void TopBar::timerCallback()
{
    // BPM
    bpmLabel_.setText(juce::String((int)std::round(processor_.getBpm()))
                      + " BPM", juce::dontSendNotification);

    // Key
    keyLabel_.setText(processor_.getCurrentKey(), juce::dontSendNotification);

    // CPU
    cpuPercent_ = processor_.getPlayHead() ? 2.5f : 0.0f; // placeholder; real impl via juce::Time
    if (auto* dev = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay())
        (void)dev; // suppress warning

    // CPU is queried from JUCE's device manager — not available directly in a plugin.
    // Phase 9: hook into host CPU reporting.

    presetNameLabel_.setText(processor_.getStateManager().getCurrentPresetName(),
                             juce::dontSendNotification);
    repaint();
}

void TopBar::paint(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    // Background
    g.fillAll(C::backgroundMid);

    // Bottom border
    g.setColour(C::border);
    g.drawLine(0.0f, (float)getHeight() - 1.0f,
               (float)getWidth(), (float)getHeight() - 1.0f, 1.0f);

    // Logo area
    drawLogo(g, { 0, 0, 160, getHeight() });

    // CPU meter
    drawCpuMeter(g, { getWidth() - 90, 10, 80, getHeight() - 20 });
}

void TopBar::drawLogo(juce::Graphics& g, juce::Rectangle<int> bounds) const
{
    using C = NoctraLookAndFeel::Colours;
    g.setFont(NoctraLookAndFeel::getHeadingFont(20.0f));
    g.setColour(C::accent);
    g.drawText("NOCTRA", bounds, juce::Justification::centred, false);
}

void TopBar::drawCpuMeter(juce::Graphics& g, juce::Rectangle<int> bounds) const
{
    using C = NoctraLookAndFeel::Colours;
    g.setFont(NoctraLookAndFeel::getDefaultFont(10.0f));
    g.setColour(C::textDim);
    g.drawText("CPU", bounds.getX(), bounds.getY(), 30, bounds.getHeight(),
               juce::Justification::centredLeft);

    juce::Rectangle<int> bar(bounds.getX() + 32, bounds.getY() + 4,
                              bounds.getWidth() - 32, bounds.getHeight() - 8);
    g.setColour(C::backgroundLight);
    g.fillRoundedRectangle(bar.toFloat(), 2.0f);

    float fillW = bar.getWidth() * juce::jlimit(0.0f, 1.0f, cpuPercent_ / 100.0f);
    juce::Colour barColour = cpuPercent_ < 60.0f ? C::meterGreen
                           : cpuPercent_ < 85.0f ? C::meterYellow
                                                 : C::meterRed;
    g.setColour(barColour);
    g.fillRoundedRectangle(bar.getX(), bar.getY(), fillW, bar.getHeight(), 2.0f);

    g.setColour(C::textSecondary);
    g.setFont(NoctraLookAndFeel::getDefaultFont(9.0f));
    g.drawText(juce::String((int)cpuPercent_) + "%", bar, juce::Justification::centred);
}

void TopBar::resized()
{
    // Logo: left 160px
    // Preset nav: centre
    // CPU: right 90px

    const int y = 10;
    const int h = getHeight() - 20;

    // Preset area: centre of remaining space
    const int presetAreaX = 180;
    const int presetAreaW = 300;
    const int bpmX = presetAreaX + presetAreaW + 20;
    const int keyX = bpmX + 100;

    prevPresetBtn_ .setBounds(presetAreaX,          y, 24, h);
    presetNameLabel_.setBounds(presetAreaX + 28,     y, presetAreaW - 56, h);
    nextPresetBtn_ .setBounds(presetAreaX + presetAreaW - 24, y, 24, h);

    bpmLabel_.setBounds(bpmX, y, 90, h);
    keyLabel_.setBounds(keyX, y, 100, h);
}
