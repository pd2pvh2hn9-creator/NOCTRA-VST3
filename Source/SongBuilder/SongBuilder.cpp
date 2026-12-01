#include "SongBuilder.h"
#include "Core/NoctraProcessor.h"
#include "Core/EventBus.h"

void SongBuilder::prepare(double sampleRate) noexcept
{
    sampleRate_      = sampleRate;
    lastPpqPosition_ = -1.0;
    wasPlaying_      = false;
    arrangement_.reset();
}

void SongBuilder::processBlock(double ppqPosition, double bpm,
                                bool isPlaying, NoctraProcessor* proc) noexcept
{
    if (!isPlaying)
    {
        if (wasPlaying_)
        {
            arrangement_.reset();
            lastPpqPosition_ = -1.0;
        }
        wasPlaying_ = false;
        return;
    }

    wasPlaying_ = true;

    if (arrangement_.getNumSections() == 0) return;

    // Calculate beats per bar from time signature (assume 4/4)
    ppqPerBar_ = 4.0;

    if (lastPpqPosition_ < 0.0)
    {
        lastPpqPosition_ = ppqPosition;
        return;
    }

    // Detect bar crossings
    double beatsPerBar = ppqPerBar_;
    int    prevBar = (int)(lastPpqPosition_ / beatsPerBar);
    int    currBar = (int)(ppqPosition      / beatsPerBar);

    if (currBar > prevBar)
    {
        int crossed = currBar - prevBar;
        for (int b = 0; b < crossed; ++b)
        {
            bool sectionChanged = arrangement_.tickBar();
            if (sectionChanged)
            {
                // Notify UI via EventBus (message thread safety: post async)
                if (proc)
                {
                    EventBus* bus = &proc->getEventBus();
                    juce::MessageManager::callAsync([bus]()
                    {
                        bus->publish(NoctraEvent::ArrangementChanged);
                    });
                }
            }
        }
    }

    lastPpqPosition_ = ppqPosition;
}

void SongBuilder::appendSection(const juce::String& name, int bars)
{
    ArrangementSection s;
    s.name       = name;
    s.lengthBars = bars;
    arrangement_.addSection(s);
}

juce::ValueTree SongBuilder::toValueTree() const
{
    return arrangement_.toValueTree();
}

void SongBuilder::fromValueTree(const juce::ValueTree& vt)
{
    arrangement_.fromValueTree(vt);
}
