#pragma once
#include <JuceHeader.h>
#include <vector>

/**
 * Arrangement — the Song Builder's section list.
 * Each section has a name, length in bars, and an index into pattern banks.
 */
struct ArrangementSection
{
    juce::String name        = "Section";
    int          lengthBars  = 4;
    int          patternBank = 0;    // which set of patterns plays in this section
    bool         muted       = false;

    juce::ValueTree toValueTree() const;
    static ArrangementSection fromValueTree(const juce::ValueTree& vt);
};

class Arrangement
{
public:
    Arrangement() = default;

    void addSection   (const ArrangementSection& s) { sections_.push_back(s); }
    void removeSection(int idx);
    void moveSection  (int from, int to);

    const ArrangementSection& getSection(int idx) const { return sections_[idx]; }
    ArrangementSection&       getSection(int idx)       { return sections_[idx]; }
    int  getNumSections() const noexcept { return (int)sections_.size(); }
    void clear()                         { sections_.clear(); currentSection_ = 0; }

    // Playback position
    int  getCurrentSection() const noexcept { return currentSection_; }
    void advanceSection() noexcept;
    void reset()          noexcept { currentSection_ = 0; barCounter_ = 0; }

    /** Called per bar when transport is playing. Returns true if section changed. */
    bool tickBar() noexcept;

    juce::ValueTree toValueTree()   const;
    void fromValueTree(const juce::ValueTree& vt);

private:
    std::vector<ArrangementSection> sections_;
    int currentSection_ = 0;
    int barCounter_     = 0;
};
