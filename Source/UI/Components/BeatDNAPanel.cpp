#include "BeatDNAPanel.h"
#include "../../Core/NoctraProcessor.h"
#include "../../Core/ParameterIDs.h"
#include "../LookAndFeel/NoctraLookAndFeel.h"

BeatDNAPanel::BeatDNAPanel(NoctraProcessor& processor)
    : processor_(processor)
{
    using namespace ParamID;
    auto& apvts = processor_.getAPVTS();

    struct SliderDef { juce::Slider& s; const char* paramId; const char* label; };
    SliderDef defs[] = {
        { energySlider_,       DNAEnergy,      "Energy"       },
        { darknessSlider_,     DNADarkness,    "Darkness"     },
        { complexitySlider_,   DNADensity,     "Complexity"   },
        { swingSlider_,        DNAGroove,      "Swing"        },
        { brightnessSlider_,   DNAMelody,      "Brightness"   },
        { bassWeightSlider_,   DNARhythm,      "Bass Weight"  },
        { spaceDepthSlider_,   DNASpace,       "Space Depth"  },
        { grooveSlider_,       DNAGroove,      "Groove"       },
        { tensionSlider_,      DNATension,     "Tension"      },
        { rawnessSlider_,      DNAAggression,  "Rawness"      },
        { atmosphereSlider_,   DNAAtmosphere,  "Atmosphere"   },
        { rhythmicPushSlider_, DNAOrganic,     "Rhythm Push"  },
        { lfoIntensitySlider_, DNAModern,      "LFO Intensity"},
        { styleBlendSlider_,   DNAEmotion,     "Style Blend"  },
    };

    for (auto& d : defs)
    {
        d.s.setSliderStyle(juce::Slider::LinearHorizontal);
        d.s.setTextBoxStyle(juce::Slider::TextBoxRight, false, 40, 18);
        addAndMakeVisible(d.s);
    }

    // Build attachments
    energyAtt_       = std::make_unique<Attach>(apvts, DNAEnergy,     energySlider_);
    darknessAtt_     = std::make_unique<Attach>(apvts, DNADarkness,   darknessSlider_);
    complexityAtt_   = std::make_unique<Attach>(apvts, DNADensity,    complexitySlider_);
    swingAtt_        = std::make_unique<Attach>(apvts, DNAMood,       swingSlider_);
    brightnessAtt_   = std::make_unique<Attach>(apvts, DNAMelody,     brightnessSlider_);
    bassWeightAtt_   = std::make_unique<Attach>(apvts, DNARhythm,     bassWeightSlider_);
    spaceDepthAtt_   = std::make_unique<Attach>(apvts, DNASpace,      spaceDepthSlider_);
    grooveAtt_       = std::make_unique<Attach>(apvts, DNAGroove,     grooveSlider_);
    tensionAtt_      = std::make_unique<Attach>(apvts, DNATension,    tensionSlider_);
    rawnessAtt_      = std::make_unique<Attach>(apvts, DNAAggression, rawnessSlider_);
    atmosphereAtt_   = std::make_unique<Attach>(apvts, DNAAtmosphere, atmosphereSlider_);
    rhythmicPushAtt_ = std::make_unique<Attach>(apvts, DNAOrganic,   rhythmicPushSlider_);
    lfoIntensityAtt_ = std::make_unique<Attach>(apvts, DNAModern,    lfoIntensitySlider_);
    styleBlendAtt_   = std::make_unique<Attach>(apvts, DNAEmotion,   styleBlendSlider_);

    titleLabel_.setText("BEAT DNA", juce::dontSendNotification);
    titleLabel_.setFont(juce::Font(18.0f, juce::Font::bold));
    titleLabel_.setColour(juce::Label::textColourId, NoctraLookAndFeel::Colours::accent);
    addAndMakeVisible(titleLabel_);
}

void BeatDNAPanel::paint(juce::Graphics& g)
{
    g.fillAll(NoctraLookAndFeel::Colours::panelBg);
}

void BeatDNAPanel::resized()
{
    const int margin   = 10;
    const int labelH   = 30;
    const int sliderH  = 24;
    const int gap      = 4;

    titleLabel_.setBounds(margin, margin, getWidth() - 2 * margin, labelH);

    juce::Slider* sliders[] = {
        &energySlider_, &darknessSlider_, &complexitySlider_, &swingSlider_,
        &brightnessSlider_, &bassWeightSlider_, &spaceDepthSlider_, &grooveSlider_,
        &tensionSlider_, &rawnessSlider_, &atmosphereSlider_, &rhythmicPushSlider_,
        &lfoIntensitySlider_, &styleBlendSlider_
    };

    int y = margin + labelH + gap;
    for (auto* s : sliders)
    {
        s->setBounds(margin, y, getWidth() - 2 * margin, sliderH);
        y += sliderH + gap;
    }
}
