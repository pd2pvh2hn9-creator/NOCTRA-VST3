#include "GrooveLab.h"

// ─── Factory grooves ──────────────────────────────────────────────────────────
static std::vector<GrooveLab::Template> buildFactoryGrooves()
{
    std::vector<GrooveLab::Template> g;

    // 0: Straight (identity)
    {
        GrooveLab::Template t;
        t.name = "Straight";
        t.timingOffset.fill(0.0f);
        t.velocityScale.fill(1.0f);
        g.push_back(t);
    }

    // 1: Classic swing (16th-note, even steps pushed late)
    {
        GrooveLab::Template t;
        t.name = "Classic Swing";
        t.timingOffset.fill(0.0f);
        t.velocityScale.fill(1.0f);
        for (int i = 0; i < 32; ++i)
        {
            if (i % 2 == 1)
            {
                t.timingOffset[i]   = 0.016f;   // ~16ms late on offbeats
                t.velocityScale[i]  = 0.85f;
            }
        }
        g.push_back(t);
    }

    // 2: Hip-hop bounce (heavy 2 & 4, ghost offbeats)
    {
        GrooveLab::Template t;
        t.name = "Hip-Hop Bounce";
        t.timingOffset.fill(0.0f);
        t.velocityScale.fill(0.7f);
        // Downbeats accent (every 4 steps = quarter note)
        for (int i = 0; i < 32; i += 4) t.velocityScale[i] = 1.0f;
        // 2 & 4 backbeats
        for (int i = 4; i < 32; i += 8) t.velocityScale[i] = 0.95f;
        // Offbeat push
        for (int i = 2; i < 32; i += 4) t.timingOffset[i] = 0.010f;
        g.push_back(t);
    }

    // 3: Reggaeton dembow (2+3 polyrhythm feel)
    {
        GrooveLab::Template t;
        t.name = "Reggaeton Dembow";
        t.timingOffset.fill(0.0f);
        t.velocityScale.fill(0.75f);
        // Kick-like accents on 1 and 3+a
        const int accents[] = { 0, 6, 8, 14 };
        for (int a : accents) { if (a < 16) { t.velocityScale[a] = 1.0f; t.timingOffset[a] = -0.005f; } }
        g.push_back(t);
    }

    // 4: Shuffled trap (off-grid 16ths)
    {
        GrooveLab::Template t;
        t.name = "Trap Shuffle";
        t.timingOffset.fill(0.0f);
        t.velocityScale.fill(0.8f);
        // Every third 16th slightly early to create triplet feel
        for (int i = 0; i < 32; i += 3)
            t.timingOffset[i % 32] = -0.008f;
        for (int i = 0; i < 32; i += 4)
            t.velocityScale[i] = 1.0f;
        g.push_back(t);
    }

    return g;
}

const std::vector<GrooveLab::Template>& GrooveLab::factoryGrooves()
{
    static const auto s_grooves = buildFactoryGrooves();
    return s_grooves;
}

// ─── GrooveLab ────────────────────────────────────────────────────────────────
GrooveLab::GrooveLab()
{
    humanizeTiming_.fill(0.0f);
    humanizeVelocity_.fill(1.0f);
}

void GrooveLab::setSwing(float amount)
{
    swing_ = juce::jlimit(0.0f, 1.0f, amount);
}

void GrooveLab::setHumanize(float amount)
{
    humanize_ = juce::jlimit(0.0f, 1.0f, amount);
    regenerateHumanize();
}

void GrooveLab::setGrooveTemplate(int index)
{
    const int n = (int)factoryGrooves().size();
    grooveIndex_ = juce::jlimit(0, n - 1, index);
}

void GrooveLab::setGrooveDepth(float depth)
{
    grooveDepth_ = juce::jlimit(0.0f, 1.0f, depth);
}

void GrooveLab::regenerateHumanize()
{
    for (int i = 0; i < 32; ++i)
    {
        // ±humanize_ * 15ms timing jitter
        humanizeTiming_[i]   = (rng_.nextFloat() * 2.0f - 1.0f) * humanize_ * 0.015f;
        // ±humanize_ * 20% velocity variation around 1.0
        humanizeVelocity_[i] = 1.0f + (rng_.nextFloat() * 2.0f - 1.0f) * humanize_ * 0.2f;
    }
}

int GrooveLab::timingOffsetSamples(int step, double sampleRate, double bpm) const noexcept
{
    const int s = step % 32;

    // Swing contribution: push even steps late
    float swingOffset = 0.0f;
    if (s % 2 == 0)
    {
        // 16th-note duration in seconds
        const double sixteenth = 60.0 / (bpm * 4.0);
        swingOffset = (float)(swing_ * sixteenth * 0.5);   // up to half a 16th late
    }

    // Groove template contribution
    float grooveOffset = 0.0f;
    const auto& tmpl = factoryGrooves()[grooveIndex_];
    grooveOffset = tmpl.timingOffset[s] * grooveDepth_;

    // Humanize
    const float humanOffset = humanizeTiming_[s];

    const float total = swingOffset + grooveOffset + humanOffset;
    return (int)(total * (float)sampleRate);
}

float GrooveLab::velocityScale(int step) const noexcept
{
    const int s = step % 32;
    const auto& tmpl = factoryGrooves()[grooveIndex_];
    const float grooveVel = juce::jmap(grooveDepth_, 0.0f, 1.0f, 1.0f, tmpl.velocityScale[s]);
    return grooveVel * humanizeVelocity_[s];
}

int GrooveLab::numGrooves() const
{
    return (int)factoryGrooves().size();
}

const GrooveLab::Template& GrooveLab::currentTemplate() const
{
    return factoryGrooves()[grooveIndex_];
}
