#pragma once
#include <JuceHeader.h>

// ─── LibraryScanner ───────────────────────────────────────────────────────────
// Background file-system scanner that walks directories looking for audio files
// and reports results via a callback (called on the message thread).

class LibraryScanner : private juce::Thread
{
public:
    struct ScanResult
    {
        juce::File         file;
        juce::String       category;
        juce::StringArray  tags;
    };

    using ResultCallback  = std::function<void(const ScanResult&)>;
    using CompleteCallback = std::function<void(int totalFound)>;

    LibraryScanner();
    ~LibraryScanner() override;

    // Supported audio extensions
    static bool isSupportedAudio(const juce::File& f);

    // Start a background scan of a folder (non-blocking, replaces any pending scan)
    void scan(const juce::File& folder,
              ResultCallback    onResult,
              CompleteCallback  onComplete);

    // Cancel any in-progress scan and wait for the thread to stop.
    void cancelAndWait();

    bool isScanning() const;

private:
    void run() override;

    // Heuristic category detection from file path/name
    static juce::String detectCategory(const juce::File& f);
    static juce::StringArray detectTags(const juce::File& f);

    juce::File           scanRoot_;
    ResultCallback       resultCallback_;
    CompleteCallback     completeCallback_;
    std::atomic<bool>    cancelled_ { false };
    std::atomic<bool>    scanning_  { false };
    juce::CriticalSection cs_;
};
