#pragma once
#include <JuceHeader.h>

/**
 * SampleLoader — loads audio files from disk into AudioBuffer<float>.
 * Supports WAV, AIFF, FLAC via JUCE AudioFormatManager.
 * All loading happens on a background thread; result posted via callback.
 */
class SampleLoader
{
public:
    struct LoadedSample
    {
        juce::AudioBuffer<float> buffer;
        double sampleRate = 44100.0;
        juce::String name;
        bool success = false;
        juce::String errorMessage;
    };

    using LoadCallback = std::function<void(LoadedSample)>;

    SampleLoader();
    ~SampleLoader();

    /** Asynchronously load a file. Callback is called on the message thread. */
    void loadAsync(const juce::File& file, LoadCallback callback);

    /** Synchronously load (blocks caller thread — use only offline). */
    LoadedSample loadSync(const juce::File& file);

    static bool isSupportedFormat(const juce::File& f);

private:
    juce::AudioFormatManager formatManager_;
    juce::ThreadPool         threadPool_{ 1 };   // single background thread

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SampleLoader)
};
