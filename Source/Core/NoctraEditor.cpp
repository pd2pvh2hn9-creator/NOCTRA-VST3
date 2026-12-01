#include "NoctraEditor.h"
#include "NoctraProcessor.h"
#include "../UI/MainComponent.h"
#include "../UI/LookAndFeel/NoctraLookAndFeel.h"

NoctraEditor::NoctraEditor(NoctraProcessor& p)
    : AudioProcessorEditor(&p),
      processor_(p)
{
    setLookAndFeel(&NoctraLookAndFeel::getInstance());
    setSize(kWidth, kHeight);
    setResizable(false, false);

    mainComponent_ = std::make_unique<MainComponent>(processor_);
    addAndMakeVisible(*mainComponent_);
}

NoctraEditor::~NoctraEditor()
{
    setLookAndFeel(nullptr);
}

void NoctraEditor::paint(juce::Graphics& g)
{
    g.fillAll(NoctraLookAndFeel::Colours::background);
}

void NoctraEditor::resized()
{
    if (mainComponent_)
        mainComponent_->setBounds(getLocalBounds());
}
