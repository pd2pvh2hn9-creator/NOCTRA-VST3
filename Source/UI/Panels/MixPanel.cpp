#include "MixPanel.h"
#include "UI/LookAndFeel/NoctraLookAndFeel.h"
#include "Core/NoctraProcessor.h"
#include "Mixer/MixerEngine.h"

static const char* kChNames[] = { "SYNTH","SAMPLER","DRUMS","EXT" };

MixPanel::MixPanel(NoctraProcessor& proc)
    : NoctraPanel(proc, "Mix")
{
    auto& laf = NoctraLookAndFeel::getInstance();

    titleLabel_.setText("MIXER", juce::dontSendNotification);
    titleLabel_.setFont(juce::Font(14.f, juce::Font::bold));
    titleLabel_.setColour(juce::Label::textColourId, NoctraLookAndFeel::Colours::accent);
    addAndMakeVisible(titleLabel_);

    for (int i = 0; i < 4; ++i)
    {
        channelLabels_[i].setText(kChNames[i], juce::dontSendNotification);
        channelLabels_[i].setFont(juce::Font(10.f, juce::Font::bold));
        channelLabels_[i].setColour(juce::Label::textColourId, NoctraLookAndFeel::Colours::textPrimary);
        channelLabels_[i].setJustificationType(juce::Justification::centred);

        volSliders_[i].setSliderStyle(juce::Slider::LinearVertical);
        volSliders_[i].setRange(0.0, 2.0, 0.01);
        volSliders_[i].setValue(1.0);
        volSliders_[i].setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
        volSliders_[i].setLookAndFeel(&laf);
        volSliders_[i].onValueChange = [this, i]()
        {
            processor_.getAudioEngine().getMixer()
                .getChannel(i).setVolume((float)volSliders_[i].getValue());
        };

        panSliders_[i].setSliderStyle(juce::Slider::RotaryVerticalDrag);
        panSliders_[i].setRange(-1.0, 1.0, 0.01);
        panSliders_[i].setValue(0.0);
        panSliders_[i].setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
        panSliders_[i].setLookAndFeel(&laf);
        panSliders_[i].onValueChange = [this, i]()
        {
            processor_.getAudioEngine().getMixer()
                .getChannel(i).setPan((float)panSliders_[i].getValue());
        };

        muteButtons_[i].setButtonText("M");
        soloButtons_[i].setButtonText("S");

        addAndMakeVisible(channelLabels_[i]);
        addAndMakeVisible(volSliders_[i]);
        addAndMakeVisible(panSliders_[i]);
        addAndMakeVisible(muteButtons_[i]);
        addAndMakeVisible(soloButtons_[i]);
    }
}

void MixPanel::paint(juce::Graphics& g)
{
    NoctraPanel::paint(g);
    auto& laf = NoctraLookAndFeel::getInstance();
    for (int i = 0; i < 4; ++i)
    {
        g.setColour(NoctraLookAndFeel::Colours::accent.withAlpha(0.1f));
        int x = 20 + i * 200;
        g.fillRoundedRectangle((float)x, 44.f, 180.f, (float)(getHeight() - 54), 6.f);
    }
}

void MixPanel::resized()
{
    titleLabel_.setBounds(10, 8, 200, 24);

    for (int i = 0; i < 4; ++i)
    {
        int x = 20 + i * 200;
        channelLabels_[i].setBounds(x,       48,  180, 20);
        panSliders_[i]   .setBounds(x + 55,  72,   70, 60);
        muteButtons_[i]  .setBounds(x + 10, 142,   40, 24);
        soloButtons_[i]  .setBounds(x + 55, 142,   40, 24);
        volSliders_[i]   .setBounds(x + 65, 175,   50, getHeight() - 190);
    }
}
