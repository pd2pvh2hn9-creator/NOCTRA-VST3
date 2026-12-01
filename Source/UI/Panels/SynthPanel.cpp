#include "SynthPanel.h"
#include "../../LookAndFeel/NoctraLookAndFeel.h"
#include "../../../Core/NoctraProcessor.h"
#include "../../../Core/ParameterIDs.h"

SynthPanel::SynthPanel(NoctraProcessor& proc)
    : NoctraPanel(proc, "Instrument")
{
    auto& apvts = proc.getAPVTS();

    // Helper lambdas
    auto attachSlider = [&](juce::Slider& s, const char* id,
                             std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>& att)
    {
        setupSlider(s);
        addAndMakeVisible(s);
        att = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, id, s);
    };

    auto attachCombo = [&](juce::ComboBox& c,
                            std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>& att,
                            const char* id)
    {
        c.setLookAndFeel(&NoctraLookAndFeel::getInstance());
        addAndMakeVisible(c);
        att = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, id, c);
    };

    // Osc waveform comboboxes — items must match parameter choices
    osc1WaveBox_.addItem("Sine",     1);
    osc1WaveBox_.addItem("Saw",      2);
    osc1WaveBox_.addItem("Square",   3);
    osc1WaveBox_.addItem("Triangle", 4);
    osc1WaveBox_.addItem("Noise",    5);
    osc2WaveBox_.addItemList(osc1WaveBox_.getItemText(0) + "\n" +
                             osc1WaveBox_.getItemText(1), 1); // duplicate for osc2

    // Proper copy
    for (int i = 1; i <= osc1WaveBox_.getNumItems(); ++i)
        osc2WaveBox_.addItem(osc1WaveBox_.getItemText(i - 1), i);

    filterTypeBox_.addItem("Low Pass",   1);
    filterTypeBox_.addItem("High Pass",  2);
    filterTypeBox_.addItem("Band Pass",  3);
    filterTypeBox_.addItem("Notch",      4);

    attachCombo(osc1WaveBox_, osc1WaveAtt_,   ParamID::Osc1Wave);
    attachCombo(osc2WaveBox_, osc2WaveAtt_,   ParamID::Osc2Wave);
    attachCombo(filterTypeBox_, filterTypeAtt_, ParamID::FilterType);

    attachSlider(osc1LevelSlider_, ParamID::Osc1Level,     osc1LevelAtt_);
    attachSlider(osc1TuneSlider_,  ParamID::Osc1Tune,      osc1TuneAtt_);
    attachSlider(osc1FineSlider_,  ParamID::Osc1Fine,      osc1FineAtt_);
    attachSlider(osc2LevelSlider_, ParamID::Osc2Level,     osc2LevelAtt_);
    attachSlider(osc2TuneSlider_,  ParamID::Osc2Tune,      osc2TuneAtt_);
    attachSlider(osc2FineSlider_,  ParamID::Osc2Fine,      osc2FineAtt_);
    attachSlider(cutoffSlider_,    ParamID::FilterCutoff,  cutoffAtt_);
    attachSlider(resonanceSlider_, ParamID::FilterResonance, resAtt_);
    attachSlider(filterEnvAmtSlider_, ParamID::FilterEnvAmt, filterEnvAmtAtt_);

    attachSlider(ampAttack_,  ParamID::AmpAttack,  ampAttAtt_);
    attachSlider(ampDecay_,   ParamID::AmpDecay,   ampDecAtt_);
    attachSlider(ampSustain_, ParamID::AmpSustain, ampSusAtt_);
    attachSlider(ampRelease_, ParamID::AmpRelease, ampRelAtt_);

    attachSlider(filtAttack_,  ParamID::FilterAttack,  filtAttAtt_);
    attachSlider(filtDecay_,   ParamID::FilterDecay,   filtDecAtt_);
    attachSlider(filtSustain_, ParamID::FilterSustain, filtSusAtt_);
    attachSlider(filtRelease_, ParamID::FilterRelease, filtRelAtt_);

    setupLabel(osc1Label_,    "OSC 1");
    setupLabel(osc2Label_,    "OSC 2");
    setupLabel(filterLabel_,  "FILTER");
    setupLabel(ampEnvLabel_,  "AMP ENV");
    setupLabel(filtEnvLabel_, "FILTER ENV");

    addAndMakeVisible(osc1Label_);
    addAndMakeVisible(osc2Label_);
    addAndMakeVisible(filterLabel_);
    addAndMakeVisible(ampEnvLabel_);
    addAndMakeVisible(filtEnvLabel_);
}

void SynthPanel::setupLabel(juce::Label& lbl, const juce::String& text)
{
    lbl.setText(text, juce::dontSendNotification);
    lbl.setFont(juce::Font(11.f, juce::Font::bold));
    lbl.setColour(juce::Label::textColourId,
                  NoctraLookAndFeel::getInstance().getAccentColour());
}

void SynthPanel::setupSlider(juce::Slider& s, const juce::String&)
{
    s.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 16);
    s.setLookAndFeel(&NoctraLookAndFeel::getInstance());
}

void SynthPanel::paint(juce::Graphics& g)
{
    NoctraPanel::paint(g);

    auto& laf = NoctraLookAndFeel::getInstance();
    g.setColour(laf.getAccentColour().withAlpha(0.15f));

    // Section backgrounds
    g.fillRoundedRectangle(10.f, 10.f, 480.f, 160.f, 6.f);  // OSC
    g.fillRoundedRectangle(10.f, 180.f, 480.f, 180.f, 6.f); // Filter
    g.fillRoundedRectangle(10.f, 370.f, 480.f, 160.f, 6.f); // Amp Env
    g.fillRoundedRectangle(500.f, 370.f, 480.f, 160.f, 6.f);// Filt Env
}

void SynthPanel::resized()
{
    // ── OSC 1 ──
    osc1Label_.setBounds(10, 12, 120, 20);
    osc1WaveBox_.setBounds(10, 35, 110, 24);
    osc1LevelSlider_.setBounds(130, 20, 70, 85);
    osc1TuneSlider_ .setBounds(205, 20, 70, 85);
    osc1FineSlider_ .setBounds(280, 20, 70, 85);

    // ── OSC 2 ──
    osc2Label_.setBounds(10, 115, 120, 20);
    osc2WaveBox_.setBounds(10, 135, 110, 24);
    osc2LevelSlider_.setBounds(130, 115, 70, 85);
    osc2TuneSlider_ .setBounds(205, 115, 70, 85);
    osc2FineSlider_ .setBounds(280, 115, 70, 85);

    // ── Filter ──
    filterLabel_.setBounds(10, 185, 120, 20);
    filterTypeBox_   .setBounds(10,  210, 110, 24);
    cutoffSlider_    .setBounds(130, 185,  70, 85);
    resonanceSlider_ .setBounds(205, 185,  70, 85);
    filterEnvAmtSlider_.setBounds(280, 185, 70, 85);

    // ── Amp Env ──
    ampEnvLabel_.setBounds(10, 375, 120, 20);
    ampAttack_  .setBounds(10,  395, 70, 85);
    ampDecay_   .setBounds(85,  395, 70, 85);
    ampSustain_ .setBounds(160, 395, 70, 85);
    ampRelease_ .setBounds(235, 395, 70, 85);

    // ── Filter Env ──
    filtEnvLabel_.setBounds(500, 375, 120, 20);
    filtAttack_  .setBounds(500, 395, 70, 85);
    filtDecay_   .setBounds(575, 395, 70, 85);
    filtSustain_ .setBounds(650, 395, 70, 85);
    filtRelease_ .setBounds(725, 395, 70, 85);
}

void SynthPanel::onShow() { repaint(); }
