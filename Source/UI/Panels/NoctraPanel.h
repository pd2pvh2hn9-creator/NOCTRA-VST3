#pragma once
#include <JuceHeader.h>

class NoctraProcessor;

/**
 * NoctraPanel — base class for all 10 main content panels.
 * Each panel fills the central 1060×710 area.
 */
class NoctraPanel : public juce::Component
{
public:
    explicit NoctraPanel(NoctraProcessor& proc, const juce::String& name)
        : processor_(proc)
    {
        setName(name);
        setOpaque(false);
    }
    ~NoctraPanel() override = default;

    /** Called when this panel becomes visible — subclasses override to refresh state. */
    virtual void onShow() {}

    /** Called when the host transport state changes — subclasses override. */
    virtual void onTransportChanged(bool /*isPlaying*/, double /*bpm*/) {}

protected:
    NoctraProcessor& processor_;

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xFF0D0520));
    }

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(NoctraPanel)
};
