#pragma once
#include <JuceHeader.h>
#include <functional>
#include <unordered_map>
#include <vector>

// ─── Event types ─────────────────────────────────────────────────────────────
enum class NoctraEvent : int
{
    // Transport
    TransportPlay,
    TransportStop,
    TransportRecord,
    BpmChanged,
    KeyChanged,

    // Navigation
    PanelChanged,

    // Beat DNA
    BeatDNAChanged,
    BeatDNAGenerate,
    BeatDNAStyleChanged,

    // Drums
    DrumPatternChanged,
    DrumStepToggled,
    DrumTrackChanged,

    // Notes / MIDI
    NoteOn,
    NoteOff,

    // Preset / Library
    PresetLoaded,
    PresetSaved,
    SoundSelected,

    // Song Builder
    SectionAdded,
    SectionRemoved,
    ArrangementChanged,

    // Synth
    SynthParamChanged,

    // Mixer
    MixerChannelChanged,

    _Count
};

// ─── EventBus ─────────────────────────────────────────────────────────────────
// Not safe to call publish() from the audio thread.
// Use only on the message/UI thread.

class EventBus
{
public:
    using Callback    = std::function<void(const juce::var&)>;
    using ListenerID  = int;
    static constexpr ListenerID InvalidID = -1;

    // Returns a unique ID; use it to unsubscribe.
    ListenerID subscribe(NoctraEvent event, Callback callback);

    // Safe to call even if ID is invalid or already removed.
    void unsubscribe(NoctraEvent event, ListenerID id);

    // Dispatches synchronously on the calling thread.
    void publish(NoctraEvent event, const juce::var& data = {});

private:
    struct Listener { ListenerID id; Callback cb; };

    juce::CriticalSection                        lock_;
    std::unordered_map<int, std::vector<Listener>> listeners_;
    ListenerID                                   nextId_{ 0 };
};
