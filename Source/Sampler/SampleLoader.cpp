#include "SampleLoader.h"

SampleLoader::SampleLoader()
{
    formatManager_.registerBasicFormats(); // WAV, AIFF, FLAC, OGG
}

SampleLoader::~SampleLoader()
{
    threadPool_.removeAllJobs(true, 2000);
}

bool SampleLoader::isSupportedFormat(const juce::File& f)
{
    static const juce::StringArray exts{ ".wav", ".aif", ".aiff", ".flac", ".ogg" };
    return exts.contains(f.getFileExtension().toLowerCase());
}

SampleLoader::LoadedSample SampleLoader::loadSync(const juce::File& file)
{
    LoadedSample result;
    result.name = file.getFileNameWithoutExtension();

    if (!file.existsAsFile())
    {
        result.errorMessage = "File not found: " + file.getFullPathName();
        return result;
    }

    std::unique_ptr<juce::AudioFormatReader> reader(
        formatManager_.createReaderFor(file));

    if (!reader)
    {
        result.errorMessage = "Unsupported format: " + file.getFileName();
        return result;
    }

    const int64_t length = reader->lengthInSamples;
    if (length <= 0 || length > 10'000'000LL) // 10M samples max (~3.8 min @44100)
    {
        result.errorMessage = "File too long or empty.";
        return result;
    }

    result.buffer.setSize((int)reader->numChannels, (int)length);
    reader->read(&result.buffer, 0, (int)length, 0, true, true);
    result.sampleRate = reader->sampleRate;
    result.success    = true;
    return result;
}

void SampleLoader::loadAsync(const juce::File& file, LoadCallback callback)
{
    threadPool_.addJob([this, file, cb = std::move(callback)]() mutable
    {
        auto result = loadSync(file);
        juce::MessageManager::callAsync([res = std::move(result), cb]() mutable
        {
            cb(std::move(res));
        });
    });
}
