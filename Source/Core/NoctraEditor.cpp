#include "NoctraEditor.h"
#include "NoctraProcessor.h"
#include "UI/MainComponent.h"
#include "UI/LookAndFeel/NoctraLookAndFeel.h"

NoctraEditor::NoctraEditor(NoctraProcessor& p)
    : AudioProcessorEditor(&p),
      processor_(p)
{
    setLookAndFeel(&NoctraLookAndFeel::getInstance());
    setResizable(false, false);

    // Create and add children BEFORE setSize() so that the resized()
    // call it triggers finds mainComponent_ already alive and sets bounds.
    mainComponent_ = std::make_unique<MainComponent>(processor_);
    addAndMakeVisible(*mainComponent_);

    setSize(kWidth, kHeight); // must be last — triggers resized()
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
