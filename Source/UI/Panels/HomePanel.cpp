#include "HomePanel.h"
#include "Core/NoctraProcessor.h"
#include "Core/AudioEngine.h"
#include "Core/ParameterIDs.h"
#include "Drums/DrumEngine.h"
#include "UI/LookAndFeel/NoctraLookAndFeel.h"

// ─────────────────────────────────────────────────────────────────────────────
//  Colour helpers
// ─────────────────────────────────────────────────────────────────────────────

static const juce::Colour kCardBg     { 0xFF130A28 };
static const juce::Colour kCardBorder { 0xFF2D1A54 };
static const juce::Colour kPadActive  { 0xFF9040C8 };
static const juce::Colour kPadInactive{ 0xFF1E1040 };

juce::Colour HomePanel::trackColour(int track) noexcept
{
    // Kick/Snare = cyan, Clap/Hihat = orange, OpenHat/Perc = gold
    switch (track)
    {
        case 0: case 1: return juce::Colour(0xFF00D4FF);
        case 2: case 3: return juce::Colour(0xFFFF8C00);
        default:        return juce::Colour(0xFFFFD700);
    }
}

void HomePanel::paintCard(juce::Graphics& g, juce::Rectangle<int> r, juce::Colour bgCol)
{
    g.setColour(bgCol);
    g.fillRoundedRectangle(r.toFloat(), 8.0f);
    g.setColour(kCardBorder);
    g.drawRoundedRectangle(r.toFloat().reduced(0.5f), 8.0f, 1.0f);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Constructor / Destructor
// ─────────────────────────────────────────────────────────────────────────────

HomePanel::HomePanel(NoctraProcessor& proc)
    : NoctraPanel(proc, "Home")
    , generateBtn_("GENERAR BEAT")
    , mutateBtn_("MUTATE")
    , randomBtn_("RANDOM")
{
    using C = NoctraLookAndFeel::Colours;

    // Default drum pattern (reggaeton/trap flavour)
    static const bool kDefault[kNumTracks][kNumSteps] = {
        { 1,0,0,0, 1,0,0,0, 1,0,0,0, 1,0,0,1 }, // Kick
        { 0,0,0,0, 1,0,0,0, 0,0,0,0, 1,0,0,0 }, // Snare
        { 0,0,1,0, 0,0,1,0, 0,0,1,0, 0,0,1,0 }, // Clap
        { 0,1,0,1, 0,1,0,1, 0,1,0,1, 0,1,0,1 }, // Hihat
        { 0,0,0,0, 0,0,1,0, 0,0,0,0, 0,0,1,0 }, // Open Hat
        { 1,0,0,0, 0,0,0,0, 1,0,0,0, 0,0,0,0 }, // Percussion
    };
    for (int t = 0; t < kNumTracks; ++t)
        for (int s = 0; s < kNumSteps; ++s)
            padState_[t][s] = kDefault[t][s];

    // ERROR 3 FIX: push initial pattern into the audio-engine StepSequencer
    syncPatternToSequencer();

    // Generator buttons
    auto styleBtn = [&](juce::TextButton& b, juce::Colour bg)
    {
        b.setColour(juce::TextButton::buttonColourId,  bg);
        b.setColour(juce::TextButton::buttonOnColourId, bg.brighter(0.2f));
        b.setColour(juce::TextButton::textColourOffId, C::textPrimary);
        addAndMakeVisible(b);
    };

    styleBtn(generateBtn_, C::accent);
    styleBtn(mutateBtn_,   C::backgroundLight);
    styleBtn(randomBtn_,   C::backgroundLight);

    // ── PianoRoll: embed as live component and wire to SynthEngine ────────
    addAndMakeVisible(pianoRoll_);

    // When the user finishes drawing/erasing notes, push the new list to the
    // audio engine so it schedules noteOn/noteOff during playback.
    pianoRoll_.onChange = [this]()
    {
        const auto& rawNotes = pianoRoll_.getNotes();
        std::vector<PianoNote> notes;
        notes.reserve(rawNotes.size());
        for (const auto& n : rawNotes)
            notes.push_back({ n.pitch, n.startBeat, n.lengthBeats, n.velocity });
        processor_.setPianoRollNotes(std::move(notes));
    };

    // ── Generate button: build a beat from the current DNA parameters ─────
    generateBtn_.onClick = [this]() { generateBeatFromDNA(); };

    // ── Mutate: flip a random 15 % of active steps ────────────────────────
    mutateBtn_.onClick = [this]()
    {
        juce::Random rng;
        for (int t = 0; t < kNumTracks; ++t)
            for (int s = 0; s < kNumSteps; ++s)
                if (rng.nextFloat() < 0.15f)
                    padState_[t][s] = !padState_[t][s];
        syncPatternToSequencer();
        repaint();
    };

    // ── Random: fully random sparse pattern ───────────────────────────────
    randomBtn_.onClick = [this]()
    {
        juce::Random rng;
        static const float kDensity[kNumTracks] = { 0.35f, 0.20f, 0.20f,
                                                     0.50f, 0.15f, 0.15f };
        for (int t = 0; t < kNumTracks; ++t)
            for (int s = 0; s < kNumSteps; ++s)
                padState_[t][s] = (rng.nextFloat() < kDensity[t]);
        syncPatternToSequencer();
        repaint();
    };
}

HomePanel::~HomePanel() = default;

// ─────────────────────────────────────────────────────────────────────────────
//  resized()
// ─────────────────────────────────────────────────────────────────────────────

void HomePanel::resized()
{
    const int W = getWidth();
    const int H = getHeight();

    // ── Tab bar ──────────────────────────────────────────────────────────
    tabBarRect_ = { 0, 0, W, kTabH };

    // ── Content area below tab bar ───────────────────────────────────────
    const int cY = kTabH + 4; // 4px gap
    const int cH = H - cY;
    const int cW = W;

    // Row A: BeatDNA | Waveform | Generador  (220px tall)
    const int rowAH = 220;
    beatDnaRect_  = { 4,          cY,      455, rowAH };
    waveformRect_ = { 463,        cY,      275, rowAH };
    generadorRect_= { 742,        cY,      cW - 742 - 4, rowAH };

    // Row B: Drum Sequencer  (210px tall, 10px gap below row A)
    const int rowBY = cY + rowAH + 6;
    const int rowBH = 210;
    drumHeaderRect_ = { 4, rowBY,      cW - 8, 28 };
    drumTracksRect_ = { 4, rowBY + 28, cW - 8, rowBH - 28 };

    // Row C: Melody Studio | Mixer  (remaining height, 6px gap below row B)
    const int rowCY = rowBY + rowBH + 6;
    const int rowCH = H - rowCY - 4;
    const int melodyW = (int)(cW * 0.60f);
    melodyRect_ = { 4,            rowCY, melodyW - 4,  rowCH };
    mixerRect_  = { 4 + melodyW,  rowCY, cW - melodyW - 8, rowCH };

    // ── Compute drum pad rects ────────────────────────────────────────────
    const int labelW   = 120;  // left label area per track
    const int padAreaX = drumTracksRect_.getX() + labelW;
    const int padAreaW = drumTracksRect_.getWidth() - labelW - 8;
    const int trackH   = drumTracksRect_.getHeight() / kNumTracks;
    const int padH     = juce::jmin(22, trackH - 8);

    // 4 groups of 4 pads; inner gap=2, group gap=6
    const int innerGap = 2;
    const int groupGap = 8;
    const int padW     = (padAreaW - 3 * groupGap - 15 * innerGap) / 16;

    for (int t = 0; t < kNumTracks; ++t)
    {
        int ty = drumTracksRect_.getY() + t * trackH + (trackH - padH) / 2;

        for (int s = 0; s < kNumSteps; ++s)
        {
            int group    = s / 4;
            int posInGrp = s % 4;
            int x = padAreaX + group * (4 * (padW + innerGap) - innerGap + groupGap)
                             + posInGrp * (padW + innerGap);
            padRects_[t][s] = { x, ty, padW, padH };
        }
    }

    // ── Generador buttons ────────────────────────────────────────────────
    const int gx = generadorRect_.getX() + 10;
    const int gw = generadorRect_.getWidth() - 20;
    const int gBtnH = 32;
    const int gBtnY0 = generadorRect_.getBottom() - 100;
    generateBtn_.setBounds(gx,          gBtnY0,          gw,  gBtnH + 4);
    mutateBtn_  .setBounds(gx,          gBtnY0 + gBtnH + 10, (gw - 4) / 2, gBtnH);
    randomBtn_  .setBounds(gx + (gw - 4) / 2 + 4,
                            gBtnY0 + gBtnH + 10, (gw - 4) / 2, gBtnH);

    // ── PianoRoll: fills the melody card area (title row reserved: 32px) ─
    pianoRoll_.setBounds(melodyRect_.withTrimmedTop(32));
}

// ─────────────────────────────────────────────────────────────────────────────
//  paint()
// ─────────────────────────────────────────────────────────────────────────────

void HomePanel::paint(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    // Panel background
    g.fillAll(C::background);

    paintTabBar(g);
    paintBeatDNA(g);
    paintWaveform(g);
    paintGenerador(g);
    paintDrumSequencer(g);
    paintMelodyStudio(g);
    paintMixer(g);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Tab bar
// ─────────────────────────────────────────────────────────────────────────────

void HomePanel::paintTabBar(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    // Tab bar background
    g.setColour(juce::Colour(0xFF0F0820));
    g.fillRect(tabBarRect_);

    g.setColour(C::border);
    g.drawLine(0.0f, (float)tabBarRect_.getBottom(),
               (float)getWidth(), (float)tabBarRect_.getBottom(), 1.0f);

    const int numTabs = (int)tabNames_.size();
    const int tabW    = getWidth() / numTabs;

    // Tab icons (simple glyphs)
    static const char* icons[] = { "\xe2\x96\xb6", "\xe2\x97\x8d", "\xe2\x96\xa3",
                                    "\xe2\x99\xaa", "\xe2\x96\xa5", "\xe2\x9c\xa8" };

    for (int i = 0; i < numTabs; ++i)
    {
        bool active = (i == selectedTab_);
        juce::Rectangle<int> tr(i * tabW, 0, tabW, kTabH);

        if (active)
        {
            // Active tab: subtle bg + bottom border stripe
            g.setColour(juce::Colour(0xFF1A0A35));
            g.fillRect(tr);
            g.setColour(C::accent);
            g.fillRect(tr.getX(), tr.getBottom() - 2, tr.getWidth(), 2);
        }

        // Icon + label
        g.setFont(NoctraLookAndFeel::getDefaultFont(10.0f));
        g.setColour(active ? C::accent : C::textDim);

        juce::String label = juce::String::fromUTF8(icons[i]) + "  " + tabNames_[(size_t)i];
        g.drawText(label, tr.reduced(4, 0), juce::Justification::centred, false);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Beat DNA
// ─────────────────────────────────────────────────────────────────────────────

void HomePanel::paintBeatDNA(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    paintCard(g, beatDnaRect_, kCardBg);
    auto r = beatDnaRect_;

    // Title
    g.setFont(NoctraLookAndFeel::getHeadingFont(13.0f).boldened());
    g.setColour(C::textPrimary);
    g.drawText("BEAT DNA", r.getX() + 10, r.getY() + 10, 180, 18,
               juce::Justification::centredLeft, false);

    g.setFont(NoctraLookAndFeel::getDefaultFont(9.5f));
    g.setColour(C::textSecondary);
    g.drawText("Define tu sonido", r.getX() + 10, r.getY() + 28, 180, 14,
               juce::Justification::centredLeft, false);

    // ── Orb visualisation ──────────────────────────────────────────────
    const float orbSize  = 120.0f;
    const float orbX     = (float)(r.getX() + 15);
    const float orbY     = (float)(r.getY() + r.getHeight()) - orbSize - 15.0f;

    // Outer glow
    for (int ring = 4; ring >= 1; --ring)
    {
        float alpha = 0.07f * ring;
        float expand = ring * 6.0f;
        g.setColour(C::accent.withAlpha(alpha));
        g.fillEllipse(orbX - expand, orbY - expand,
                      orbSize + expand * 2, orbSize + expand * 2);
    }

    // Main orb gradient
    juce::ColourGradient orbGrad(
        juce::Colour(0xFF9B40E8), orbX + orbSize * 0.3f, orbY + orbSize * 0.3f,
        juce::Colour(0xFF3D0A80), orbX + orbSize * 0.7f, orbY + orbSize * 0.7f,
        true);
    g.setGradientFill(orbGrad);
    g.fillEllipse(orbX, orbY, orbSize, orbSize);

    // Inner shine
    juce::ColourGradient shine(
        juce::Colour(0x50FFFFFF), orbX + orbSize * 0.25f, orbY + orbSize * 0.15f,
        juce::Colour(0x00FFFFFF), orbX + orbSize * 0.5f,  orbY + orbSize * 0.5f,
        false);
    g.setGradientFill(shine);
    g.fillEllipse(orbX + orbSize * 0.1f, orbY + orbSize * 0.05f,
                  orbSize * 0.5f, orbSize * 0.45f);

    // Orb border
    g.setColour(C::accent.withAlpha(0.5f));
    g.drawEllipse(orbX, orbY, orbSize, orbSize, 1.5f);

    // ── 5 Parameter rows ──────────────────────────────────────────────
    const juce::StringArray labels{ "Mood", "Energy", "Melody", "Rhythm", "Space" };
    const juce::StringArray values{ "Dark", "85%", "70%", "75%", "60%" };

    const int paramX   = r.getX() + 150;
    const int paramW   = r.getWidth() - 160;
    const int firstParamY = r.getY() + 50;
    const int rowH     = (r.getHeight() - 60) / 5;

    for (int i = 0; i < 5; ++i)
    {
        int ry = firstParamY + i * rowH;

        // Label
        g.setFont(NoctraLookAndFeel::getDefaultFont(10.5f));
        g.setColour(C::textSecondary);
        g.drawText(labels[i], paramX, ry, 55, rowH, juce::Justification::centredLeft, false);

        // Value dropdown
        juce::Rectangle<int> dropR(paramX + 58, ry + (rowH - 24) / 2, paramW - 58, 24);
        g.setColour(juce::Colour(0xFF1E1040));
        g.fillRoundedRectangle(dropR.toFloat(), 4.0f);
        g.setColour(kCardBorder);
        g.drawRoundedRectangle(dropR.toFloat(), 4.0f, 1.0f);

        g.setFont(NoctraLookAndFeel::getDefaultFont(10.5f));
        g.setColour(C::textPrimary);
        g.drawText(values[i], dropR.getX() + 8, dropR.getY(),
                   dropR.getWidth() - 20, dropR.getHeight(),
                   juce::Justification::centredLeft, false);

        // Dropdown arrow
        g.setColour(C::textSecondary);
        const float ax = (float)(dropR.getRight() - 14);
        const float ay = (float)(dropR.getCentreY() - 2);
        g.drawText("\xe2\x96\xbe", (int)ax, (int)ay, 10, 10,
                   juce::Justification::centred, false);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Waveform display
// ─────────────────────────────────────────────────────────────────────────────

void HomePanel::paintWaveform(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    paintCard(g, waveformRect_, juce::Colour(0xFF0F0820));
    auto r = waveformRect_.reduced(6, 10);

    // Draw stylized waveform bars
    const int numBars = 48;
    const float barW  = (float)r.getWidth() / numBars - 1.0f;
    const float midY  = (float)(r.getY() + r.getHeight() / 2);
    const float maxH  = (float)(r.getHeight() / 2 - 4);

    // Create a visually interesting pattern using a pseudo-random envelope
    static const float kEnvelope[] = {
        0.3f,0.5f,0.4f,0.7f,0.9f,0.95f,0.8f,0.6f,
        0.7f,0.85f,0.9f,0.75f,0.6f,0.5f,0.65f,0.8f,
        0.95f,1.0f,0.9f,0.75f,0.6f,0.7f,0.8f,0.75f,
        0.5f,0.4f,0.55f,0.7f,0.85f,0.9f,0.8f,0.65f,
        0.6f,0.75f,0.9f,0.95f,0.85f,0.7f,0.6f,0.5f,
        0.4f,0.55f,0.7f,0.6f,0.4f,0.3f,0.2f,0.15f
    };

    for (int i = 0; i < numBars; ++i)
    {
        float env = kEnvelope[i % 48];
        float noise = 0.1f * ((i * 7919 + 13) % 100) / 100.0f;
        float h = (env + noise) * maxH;

        float x = (float)r.getX() + i * ((float)r.getWidth() / numBars);

        // Gradient bar
        juce::ColourGradient grad(
            C::accent.withAlpha(0.9f), x, midY - h,
            C::accent.withAlpha(0.3f), x, midY + h, false);
        g.setGradientFill(grad);

        g.fillRect(x, midY - h, barW, h * 2.0f);
    }

    // Overlay glow at centre
    juce::ColourGradient glow(
        juce::Colour(0x30BB88FF), (float)r.getCentreX(), midY,
        juce::Colour(0x00000000), (float)r.getX(), midY, true);
    g.setGradientFill(glow);
    g.fillRect(r);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Generador Inteligente
// ─────────────────────────────────────────────────────────────────────────────

void HomePanel::paintGenerador(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    paintCard(g, generadorRect_, juce::Colour(0xFF0F0820));
    auto r = generadorRect_;

    // Draw dark hooded figure silhouette
    {
        const float figW  = (float)r.getWidth() * 0.5f;
        const float figH  = (float)r.getHeight() * 0.72f;
        const float figX  = (float)(r.getRight()) - figW - 4.0f;
        const float figY  = (float)(r.getY()) + 4.0f;

        // Shadow glow behind figure
        juce::ColourGradient shadowGrad(
            C::accent.withAlpha(0.15f), figX + figW * 0.5f, figY + figH * 0.5f,
            juce::Colour(0x00000000), figX, figY, true);
        g.setGradientFill(shadowGrad);
        g.fillEllipse(figX - 10, figY + figH * 0.2f, figW + 20, figH * 0.9f);

        // Figure silhouette (simplified cloak shape)
        juce::Path figure;
        float cx = figX + figW * 0.5f;
        // Hood (circle)
        figure.addEllipse(cx - figW * 0.22f, figY + 5.0f, figW * 0.44f, figW * 0.44f);
        // Cloak body
        figure.startNewSubPath(cx - figW * 0.42f, figY + figW * 0.3f);
        figure.quadraticTo(cx - figW * 0.6f, figY + figH * 0.6f,
                           cx - figW * 0.5f, figY + figH);
        figure.lineTo(cx + figW * 0.5f, figY + figH);
        figure.quadraticTo(cx + figW * 0.6f, figY + figH * 0.6f,
                           cx + figW * 0.42f, figY + figW * 0.3f);
        figure.closeSubPath();

        g.setColour(juce::Colour(0xFF0A0520));
        g.fillPath(figure);
        g.setColour(C::accent.withAlpha(0.3f));
        g.strokePath(figure, juce::PathStrokeType(1.0f));

        // X eyes
        const float eyeY = figY + figW * 0.14f;
        g.setColour(C::accent.withAlpha(0.8f));
        g.drawLine(cx - 12.0f, eyeY - 4.0f, cx - 6.0f, eyeY + 4.0f, 2.0f);
        g.drawLine(cx - 12.0f, eyeY + 4.0f, cx - 6.0f, eyeY - 4.0f, 2.0f);
        g.drawLine(cx + 6.0f, eyeY - 4.0f, cx + 12.0f, eyeY + 4.0f, 2.0f);
        g.drawLine(cx + 6.0f, eyeY + 4.0f, cx + 12.0f, eyeY - 4.0f, 2.0f);
    }

    // Title text
    g.setFont(NoctraLookAndFeel::getHeadingFont(12.0f).boldened());
    g.setColour(C::textPrimary);
    g.drawText("GENERADOR INTELIGENTE", r.getX() + 10, r.getY() + 10, r.getWidth() - 14, 18,
               juce::Justification::centredLeft, false);

    g.setFont(NoctraLookAndFeel::getDefaultFont(9.5f));
    g.setColour(C::textSecondary);
    g.drawText("Crea una base al instante", r.getX() + 10, r.getY() + 28, r.getWidth() - 14, 14,
               juce::Justification::centredLeft, false);

    // Buttons are drawn by JUCE (addAndMakeVisible in constructor)
    // but we draw a label next to Mutate and Random
    g.setFont(NoctraLookAndFeel::getDefaultFont(9.5f));
    g.setColour(C::textSecondary.withAlpha(0.7f));
}

// ─────────────────────────────────────────────────────────────────────────────
//  Drum Sequencer
// ─────────────────────────────────────────────────────────────────────────────

void HomePanel::paintDrumSequencer(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    // Outer card spanning both header and tracks rows
    juce::Rectangle<int> fullDrumRect = drumHeaderRect_.getUnion(drumTracksRect_).expanded(0, 2);
    paintCard(g, fullDrumRect, kCardBg);

    // ── Header ─────────────────────────────────────────────────────────
    auto hdr = drumHeaderRect_;

    g.setFont(NoctraLookAndFeel::getHeadingFont(11.5f).boldened());
    g.setColour(C::textPrimary);
    g.drawText("DRUM SEQUENCER", hdr.getX() + 8, hdr.getY() + 2, 160, hdr.getHeight() - 4,
               juce::Justification::centredLeft, false);

    // Controls: Swing, Velocity, Fills
    struct Ctrl { const char* label; const char* value; };
    Ctrl ctrls[] = { {"Swing", "16%"}, {"Velocity", "100%"}, {"Fills", ""} };
    int cx = hdr.getX() + 180;
    for (auto& c : ctrls)
    {
        g.setFont(NoctraLookAndFeel::getDefaultFont(9.5f));
        g.setColour(C::textSecondary);
        g.drawText(c.label, cx, hdr.getY() + 2, 60, hdr.getHeight() - 4,
                   juce::Justification::centredLeft, false);

        juce::Rectangle<int> vbox(cx + 48, hdr.getY() + 5, 42, hdr.getHeight() - 10);
        g.setColour(juce::Colour(0xFF1E1040));
        g.fillRoundedRectangle(vbox.toFloat(), 3.0f);
        g.setColour(kCardBorder);
        g.drawRoundedRectangle(vbox.toFloat(), 3.0f, 1.0f);
        g.setFont(NoctraLookAndFeel::getDefaultFont(9.5f));
        g.setColour(C::textPrimary);
        g.drawText(c.value, vbox.getX() + 4, vbox.getY(), vbox.getWidth() - 4, vbox.getHeight(),
                   juce::Justification::centredLeft, false);
        cx += 100;
    }

    // ── Beat number labels ─────────────────────────────────────────────
    const int labelW   = 120;
    const int padAreaX = drumTracksRect_.getX() + labelW;
    const int trackH   = drumTracksRect_.getHeight() / kNumTracks;
    const int padH     = juce::jmin(22, trackH - 8);
    const int padW     = padRects_[0][1].getX() - padRects_[0][0].getX() - 2;

    for (int beat = 0; beat < 4; ++beat)
    {
        int stepIdx = beat * 4;
        if (stepIdx < kNumSteps)
        {
            int bx = padRects_[0][stepIdx].getX();
            g.setFont(NoctraLookAndFeel::getDefaultFont(9.0f));
            g.setColour(C::textSecondary);
            g.drawText(juce::String(beat + 1), bx, drumHeaderRect_.getY() + 2,
                       40, drumHeaderRect_.getHeight() - 4,
                       juce::Justification::centredLeft, false);
        }
    }

    // ── Track rows ─────────────────────────────────────────────────────
    static const char* kTrackNames[] = { "Kick", "Snare", "Clap", "Hihat", "Open Hat", "Percussion" };

    for (int t = 0; t < kNumTracks; ++t)
    {
        int ty = drumTracksRect_.getY() + t * trackH;

        // Track separator line
        if (t > 0)
        {
            g.setColour(kCardBorder.withAlpha(0.5f));
            g.drawLine((float)drumTracksRect_.getX(), (float)ty,
                       (float)drumTracksRect_.getRight(), (float)ty, 0.5f);
        }

        // Track colour dot
        juce::Colour tc = trackColour(t);
        g.setColour(tc);
        g.fillEllipse((float)(drumTracksRect_.getX() + 8),
                      (float)(ty + (trackH - 10) / 2), 10.0f, 10.0f);

        // Track name
        g.setFont(NoctraLookAndFeel::getDefaultFont(10.5f));
        g.setColour(C::textPrimary);
        g.drawText(kTrackNames[t],
                   drumTracksRect_.getX() + 24, ty,
                   labelW - 30, trackH,
                   juce::Justification::centredLeft, false);

        // Dropdown arrow
        g.setColour(C::textSecondary);
        g.drawText("\xe2\x96\xbe",
                   drumTracksRect_.getX() + labelW - 20, ty + (trackH - 14) / 2,
                   16, 14, juce::Justification::centred, false);

        // ── Pads ───────────────────────────────────────────────────────
        for (int s = 0; s < kNumSteps; ++s)
        {
            auto pr = padRects_[t][s];
            bool active = padState_[t][s];

            if (active)
            {
                // Active pad: bright purple with glow
                juce::ColourGradient padGrad(
                    kPadActive.brighter(0.2f), (float)pr.getCentreX(), (float)pr.getY(),
                    kPadActive.darker(0.2f),   (float)pr.getCentreX(), (float)pr.getBottom(),
                    false);
                g.setGradientFill(padGrad);
                g.fillRoundedRectangle(pr.toFloat(), 3.0f);

                // Subtle glow around active pad
                g.setColour(kPadActive.withAlpha(0.25f));
                g.drawRoundedRectangle(pr.toFloat().expanded(1.5f), 4.0f, 1.5f);
            }
            else
            {
                // Inactive pad
                g.setColour(kPadInactive);
                g.fillRoundedRectangle(pr.toFloat(), 3.0f);
                g.setColour(kCardBorder.withAlpha(0.5f));
                g.drawRoundedRectangle(pr.toFloat(), 3.0f, 0.5f);
            }
        }
    }

    juce::ignoreUnused(padW, padH);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Melody Studio
// ─────────────────────────────────────────────────────────────────────────────

void HomePanel::paintMelodyStudio(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    paintCard(g, melodyRect_, kCardBg);
    auto r = melodyRect_;

    // Title + buttons
    g.setFont(NoctraLookAndFeel::getHeadingFont(11.5f).boldened());
    g.setColour(C::textPrimary);
    g.drawText("MELODY STUDIO", r.getX() + 10, r.getY() + 8, 160, 16,
               juce::Justification::centredLeft, false);

    // ── Piano roll area ────────────────────────────────────────────────
    const int pianoW  = 36;
    const int rollY   = r.getY() + 32;
    const int rollH   = r.getHeight() - 36;
    const int numKeys = 24; // 2 octaves
    const float keyH  = (float)rollH / numKeys;

    // Piano keys (left strip)
    static const bool kIsBlack[] = { false,true,false,true,false,false,true,false,true,false,true,false };

    for (int k = 0; k < numKeys; ++k)
    {
        bool black = kIsBlack[k % 12];
        float ky = (float)(rollY + k * keyH);
        if (black)
        {
            g.setColour(juce::Colour(0xFF0A0520));
            g.fillRect((float)(r.getX() + 6), ky + 1.0f, (float)(pianoW - 12), keyH - 2.0f);
        }
        else
        {
            g.setColour(juce::Colour(0xFF2A1850));
            g.fillRect((float)(r.getX() + 2), ky + 0.5f, (float)(pianoW - 4), keyH - 1.0f);
            g.setColour(kCardBorder);
            g.drawLine((float)(r.getX() + 2), ky, (float)(r.getX() + pianoW - 4), ky, 0.5f);
        }
    }

    // Grid
    const int gridX = r.getX() + pianoW + 4;
    const int gridW = r.getWidth() - pianoW - 8;

    g.setColour(juce::Colour(0xFF0F0828));
    g.fillRect(gridX, rollY, gridW, rollH);

    // Grid lines (vertical - beats)
    g.setColour(kCardBorder.withAlpha(0.5f));
    for (int beat = 0; beat <= 16; ++beat)
    {
        float x = (float)gridX + beat * gridW / 16.0f;
        float thickness = (beat % 4 == 0) ? 1.0f : 0.4f;
        g.drawLine(x, (float)rollY, x, (float)(rollY + rollH), thickness);
    }

    // Grid lines (horizontal - keys)
    for (int k = 0; k <= numKeys; ++k)
    {
        float y = (float)rollY + k * keyH;
        g.drawLine((float)gridX, y, (float)(gridX + gridW), y, 0.3f);
    }

    // Sample notes (pre-drawn melody)
    struct Note { int step; int key; int len; };
    static const Note kNotes[] = {
        {0,20,2}, {2,18,2}, {4,20,1}, {5,17,1}, {6,15,2},
        {8,20,2}, {10,18,2}, {12,22,1}, {13,20,1}, {14,18,4},
        {0,8,8}, {8,8,8}  // bass notes
    };

    g.setColour(C::accent.withAlpha(0.85f));
    for (auto& n : kNotes)
    {
        float nx = (float)gridX + n.step * gridW / 16.0f;
        float ny = (float)rollY + n.key * keyH;
        float nw = n.len * gridW / 16.0f - 2.0f;
        g.fillRoundedRectangle(nx + 1.0f, ny + 1.0f, nw, keyH - 2.0f, 2.0f);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Mixer
// ─────────────────────────────────────────────────────────────────────────────

void HomePanel::paintMixer(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    paintCard(g, mixerRect_, kCardBg);
    auto r = mixerRect_;

    // Title
    g.setFont(NoctraLookAndFeel::getHeadingFont(11.5f).boldened());
    g.setColour(C::textPrimary);
    g.drawText("MIXER", r.getX() + 10, r.getY() + 8, 80, 16,
               juce::Justification::centredLeft, false);

    // Channel strips
    static const char* kChNames[] = { "Kick","Snare","Hat","Melody","Bass","Vocal","FX","Master" };
    static const float kFaderLevels[] = { 0.75f, 0.65f, 0.55f, 0.70f, 0.80f, 0.50f, 0.60f, 0.90f };
    static const float kVuLevels[]    = { 0.72f, 0.63f, 0.50f, 0.68f, 0.78f, 0.45f, 0.57f, 0.88f };

    const int numCh    = 8;
    const int chAreaY  = r.getY() + 30;
    const int chAreaH  = r.getHeight() - 34;
    const int chW      = r.getWidth() / numCh;

    for (int ch = 0; ch < numCh; ++ch)
    {
        int cx = r.getX() + ch * chW;
        bool isMaster = (ch == numCh - 1);

        // Separator
        if (ch > 0)
        {
            g.setColour(kCardBorder.withAlpha(0.4f));
            g.drawLine((float)cx, (float)(chAreaY + 5), (float)cx, (float)(chAreaY + chAreaH - 5), 0.5f);
        }

        const int knobSize  = 24;
        const int knobX     = cx + (chW - knobSize) / 2;
        const int knobY     = chAreaY + 4;

        // Knob background
        g.setColour(juce::Colour(0xFF1E1040));
        g.fillEllipse((float)knobX, (float)knobY, (float)knobSize, (float)knobSize);
        g.setColour(C::border);
        g.drawEllipse((float)knobX, (float)knobY, (float)knobSize, (float)knobSize, 1.5f);

        // Knob indicator line (at ~270°)
        const float angle = juce::MathConstants<float>::pi * 0.75f + kFaderLevels[ch] * juce::MathConstants<float>::pi * 1.5f;
        const float kx = knobX + knobSize * 0.5f;
        const float ky = knobY + knobSize * 0.5f;
        const float kr = knobSize * 0.4f;
        g.setColour(isMaster ? C::accentBright : C::accent);
        g.drawLine(kx, ky, kx + kr * std::cos(angle), ky + kr * std::sin(angle), 2.0f);

        // Fader track
        const int faderX    = cx + (chW - 8) / 2;
        const int faderTrackY = chAreaY + knobSize + 12;
        const int faderTrackH = chAreaH - knobSize - 36;

        g.setColour(juce::Colour(0xFF1A0C30));
        g.fillRoundedRectangle((float)faderX, (float)faderTrackY,
                               8.0f, (float)faderTrackH, 3.0f);

        // Fader fill
        float fillFrac = kFaderLevels[ch];
        int fillH = (int)(faderTrackH * fillFrac);
        int fillY = faderTrackY + faderTrackH - fillH;
        g.setColour(isMaster ? C::accentLight : C::accent.withAlpha(0.8f));
        g.fillRoundedRectangle((float)faderX, (float)fillY, 8.0f, (float)fillH, 3.0f);

        // Fader thumb
        int thumbY = fillY - 6;
        g.setColour(C::textPrimary);
        g.fillRoundedRectangle((float)(cx + 2), (float)thumbY, (float)(chW - 4), 12.0f, 3.0f);

        // VU meter (small strip next to fader)
        const int vuX = faderX + 10;
        const int vuW = 6;
        g.setColour(juce::Colour(0xFF1A0C30));
        g.fillRoundedRectangle((float)vuX, (float)faderTrackY, (float)vuW, (float)faderTrackH, 2.0f);

        float vuFill = kVuLevels[ch] * faderTrackH;
        juce::Colour vuCol = kVuLevels[ch] < 0.65f ? C::meterGreen
                           : kVuLevels[ch] < 0.85f ? C::meterYellow
                                                    : C::meterRed;
        g.setColour(vuCol.withAlpha(0.9f));
        g.fillRoundedRectangle((float)vuX, (float)(faderTrackY + faderTrackH - (int)vuFill),
                               (float)vuW, vuFill, 2.0f);

        // Channel name
        g.setFont(NoctraLookAndFeel::getDefaultFont(8.5f));
        g.setColour(isMaster ? C::accentBright : C::textSecondary);
        g.drawText(kChNames[ch], cx, chAreaY + chAreaH - 16, chW, 15,
                   juce::Justification::centred, false);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Mouse interaction
// ─────────────────────────────────────────────────────────────────────────────

void HomePanel::mouseDown(const juce::MouseEvent& e)
{
    const auto pt = e.getPosition();

    // ── Tab bar clicks ────────────────────────────────────────────────
    if (tabBarRect_.contains(pt))
    {
        const int numTabs = (int)tabNames_.size();
        const int tabW    = getWidth() / numTabs;
        int tab = pt.getX() / tabW;
        if (tab >= 0 && tab < numTabs && tab != selectedTab_)
        {
            selectedTab_ = tab;
            repaint(tabBarRect_);
        }
        return;
    }

    // ── Drum pad clicks ───────────────────────────────────────────────
    for (int t = 0; t < kNumTracks; ++t)
    {
        for (int s = 0; s < kNumSteps; ++s)
        {
            if (padRects_[t][s].contains(pt))
            {
                padState_[t][s] = !padState_[t][s];
                // ERROR 3 FIX: mirror the toggle into the audio-engine StepSequencer
                processor_.getAudioEngine().getDrumEngine()
                    .getSequencer().getTrack(t).setStep(s, padState_[t][s]);
                repaint(drumTracksRect_.expanded(0, 4));
                return;
            }
        }
    }
}

void HomePanel::onShow()
{
    repaint();
}

// ─────────────────────────────────────────────────────────────────────────────
//  syncPatternToSequencer  — ERROR 3 FIX
//  Copies the full padState_ grid into DrumEngine's StepSequencer so the
//  audio thread plays exactly what the UI shows.
//  HomePanel has 6 tracks; StepSequencer has 8. We sync only the 6 we own.
// ─────────────────────────────────────────────────────────────────────────────
void HomePanel::syncPatternToSequencer()
{
    auto& seq = processor_.getAudioEngine().getDrumEngine().getSequencer();
    for (int t = 0; t < kNumTracks; ++t)
        for (int s = 0; s < kNumSteps; ++s)
            seq.getTrack(t).setStep(s, padState_[t][s]);
}

// ─────────────────────────────────────────────────────────────────────────────
//  generateBeatFromDNA
//  Reads Beat DNA parameters and generates a rhythmic pattern tuned to the
//  current mood. All randomness is seeded from the DNA values so repeated
//  presses with the same DNA produce the same beat (deterministic).
//
//  Track layout (matches default kDefault order):
//    0=Kick  1=Snare  2=Clap  3=Hihat  4=Open Hat  5=Percussion
// ─────────────────────────────────────────────────────────────────────────────
void HomePanel::generateBeatFromDNA()
{
    using namespace ParamID;
    auto& apvts = processor_.getAPVTS();

    auto get = [&](const char* id) -> float {
        auto* p = apvts.getRawParameterValue(id);
        return p ? p->load() : 0.5f;
    };

    const float complexity = get(DnaComplexity);
    const float energy     = get(DnaEnergy);
    const float groove     = get(DnaGroove);

    // Seed from quantised DNA so small knob moves don't totally change beat
    const uint32_t seed = (uint32_t)(complexity * 100)
                        | ((uint32_t)(energy    * 100) << 8)
                        | ((uint32_t)(groove    * 100) << 16);
    juce::Random rng((int64_t)seed);

    // Clear pattern
    for (int t = 0; t < kNumTracks; ++t)
        for (int s = 0; s < kNumSteps; ++s)
            padState_[t][s] = false;

    // ── Kick (track 0) ───────────────────────────────────────────────────
    // Always on beat 1 (step 0); beat 3 (step 8) if energy > 0.3
    padState_[0][0] = true;
    if (energy > 0.3f)  padState_[0][8]  = true;
    if (energy > 0.6f)  padState_[0][14] = true;  // anticipated end-of-bar
    // complexity adds ghost kicks
    if (complexity > 0.4f && rng.nextFloat() < complexity)
        padState_[0][4]  = true;  // step 5 (beat 2)
    if (complexity > 0.6f && rng.nextFloat() < complexity)
        padState_[0][12] = true;

    // ── Snare (track 1) ──────────────────────────────────────────────────
    padState_[1][4]  = true;   // beat 2
    padState_[1][12] = true;   // beat 4
    if (complexity > 0.5f && rng.nextFloat() < complexity * 0.5f)
        padState_[1][6] = true;  // ghost snare step 7

    // ── Clap (track 2) ───────────────────────────────────────────────────
    if (energy > 0.4f)  padState_[2][4]  = true;
    if (energy > 0.4f)  padState_[2][12] = true;
    if (complexity > 0.7f && rng.nextFloat() < 0.6f)
        padState_[2][10] = true;

    // ── Hihat (track 3) ──────────────────────────────────────────────────
    // 8th notes baseline; complexity adds 16ths
    for (int s = 0; s < 16; s += 2)
        padState_[3][s] = true;
    if (complexity > 0.3f)
    {
        // Fill in 16ths probabilistically
        for (int s = 1; s < 16; s += 2)
            if (rng.nextFloat() < complexity * 0.7f)
                padState_[3][s] = true;
    }
    // Open hat drops on off-beats (remove some closed hats)
    if (groove > 0.4f && energy > 0.3f)
        padState_[3][2]  = false;  // leave gap for open hat

    // ── Open Hat (track 4) ───────────────────────────────────────────────
    if (groove > 0.3f)  padState_[4][2]  = true;   // step 3 (off-beat)
    if (groove > 0.5f)  padState_[4][10] = true;
    if (complexity > 0.6f && rng.nextFloat() < 0.5f)
        padState_[4][6] = true;

    // ── Percussion / shaker (track 5) ────────────────────────────────────
    for (int s = 0; s < 16; ++s)
        if (rng.nextFloat() < complexity * 0.4f)
            padState_[5][s] = true;

    // Push to audio engine
    syncPatternToSequencer();
    repaint(drumTracksRect_.expanded(0, 4));
}
