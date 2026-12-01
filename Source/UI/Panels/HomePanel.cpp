#include "HomePanel.h"
#include "UI/LookAndFeel/NoctraLookAndFeel.h"

HomePanel::HomePanel(NoctraProcessor& proc)
    : NoctraPanel(proc, "Home")
{
    auto& laf = NoctraLookAndFeel::getInstance();

    titleLabel_.setText("NOCTRA", juce::dontSendNotification);
    titleLabel_.setFont(juce::Font(48.f, juce::Font::bold));
    titleLabel_.setColour(juce::Label::textColourId, NoctraLookAndFeel::Colours::accent);
    titleLabel_.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(titleLabel_);

    subtitleLabel_.setText("Beat Production System  |  Select a module from the sidebar",
                            juce::dontSendNotification);
    subtitleLabel_.setFont(juce::Font(16.f));
    subtitleLabel_.setColour(juce::Label::textColourId, NoctraLookAndFeel::Colours::textPrimary.withAlpha(0.7f));
    subtitleLabel_.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(subtitleLabel_);
}

void HomePanel::paint(juce::Graphics& g)
{
    NoctraPanel::paint(g);

    // Gradient overlay — dark purple vignette
    juce::ColourGradient grad(juce::Colour(0xFF1A0A35), (float)getWidth() * 0.5f, 0.f,
                              juce::Colour(0xFF0D0520), (float)getWidth() * 0.5f, (float)getHeight(),
                              false);
    g.setGradientFill(grad);
    g.fillAll();
}

void HomePanel::resized()
{
    int cx = getWidth()  / 2;
    int cy = getHeight() / 2;

    titleLabel_   .setBounds(cx - 200, cy - 60, 400, 70);
    subtitleLabel_.setBounds(cx - 300, cy + 20,  600, 30);
}

void HomePanel::onShow()
{
    repaint();
}
