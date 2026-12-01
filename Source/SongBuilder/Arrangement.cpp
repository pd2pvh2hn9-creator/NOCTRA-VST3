#include "Arrangement.h"

// ─── ArrangementSection ──────────────────────────────────────────────────────

juce::ValueTree ArrangementSection::toValueTree() const
{
    juce::ValueTree vt("Section");
    vt.setProperty("name",        name,        nullptr);
    vt.setProperty("lengthBars",  lengthBars,  nullptr);
    vt.setProperty("patternBank", patternBank, nullptr);
    vt.setProperty("muted",       muted,       nullptr);
    return vt;
}

ArrangementSection ArrangementSection::fromValueTree(const juce::ValueTree& vt)
{
    ArrangementSection s;
    s.name        = vt.getProperty("name",        "Section").toString();
    s.lengthBars  = (int)vt.getProperty("lengthBars",  4);
    s.patternBank = (int)vt.getProperty("patternBank", 0);
    s.muted       = (bool)vt.getProperty("muted",      false);
    return s;
}

// ─── Arrangement ─────────────────────────────────────────────────────────────

void Arrangement::removeSection(int idx)
{
    if (idx >= 0 && idx < (int)sections_.size())
    {
        sections_.erase(sections_.begin() + idx);
        if (currentSection_ >= (int)sections_.size())
            currentSection_ = std::max(0, (int)sections_.size() - 1);
    }
}

void Arrangement::moveSection(int from, int to)
{
    if (from < 0 || from >= (int)sections_.size()) return;
    if (to   < 0 || to   >= (int)sections_.size()) return;
    if (from == to) return;

    auto s = sections_[from];
    sections_.erase(sections_.begin() + from);
    sections_.insert(sections_.begin() + to, s);
}

void Arrangement::advanceSection() noexcept
{
    if (sections_.empty()) return;
    currentSection_ = (currentSection_ + 1) % (int)sections_.size();
    barCounter_     = 0;
}

bool Arrangement::tickBar() noexcept
{
    if (sections_.empty()) return false;

    ++barCounter_;
    const auto& sec = sections_[currentSection_];

    if (barCounter_ >= sec.lengthBars)
    {
        advanceSection();
        return true;
    }
    return false;
}

juce::ValueTree Arrangement::toValueTree() const
{
    juce::ValueTree vt("Arrangement");
    vt.setProperty("currentSection", currentSection_, nullptr);
    for (const auto& s : sections_)
        vt.addChild(s.toValueTree(), -1, nullptr);
    return vt;
}

void Arrangement::fromValueTree(const juce::ValueTree& vt)
{
    sections_.clear();
    currentSection_ = (int)vt.getProperty("currentSection", 0);
    for (int i = 0; i < vt.getNumChildren(); ++i)
        sections_.push_back(ArrangementSection::fromValueTree(vt.getChild(i)));
}
