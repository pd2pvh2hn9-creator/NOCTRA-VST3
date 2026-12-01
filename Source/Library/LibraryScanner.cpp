#include "LibraryScanner.h"

static const juce::StringArray kAudioExtensions { ".wav", ".aif", ".aiff", ".flac", ".ogg", ".mp3" };

bool LibraryScanner::isSupportedAudio(const juce::File& f)
{
    const auto ext = f.getFileExtension().toLowerCase();
    return kAudioExtensions.contains(ext);
}

juce::String LibraryScanner::detectCategory(const juce::File& f)
{
    // Check parent folder name first, then filename
    juce::String context = f.getParentDirectory().getFileName().toLowerCase()
                           + " " + f.getFileNameWithoutExtension().toLowerCase();

    if (context.containsAny("kick bd bass drum kik"))             return "Kicks";
    if (context.containsAny("snare sn rim clap"))                 return "Snares";
    if (context.containsAny("hat hh hihat hi-hat cymbal"))        return "Hi-Hats";
    if (context.containsAny("perc percussion conga bongo shaker")) return "Percussion";
    if (context.containsAny("808 sub bass"))                      return "808 & Bass";
    if (context.containsAny("loop drum break"))                   return "Loops";
    if (context.containsAny("vox vocal choir voice"))             return "Vocals";
    if (context.containsAny("fx effect sweep rise"))              return "FX";
    if (context.containsAny("synth lead pad arp"))                return "Synths";
    if (context.containsAny("chord chords keys piano"))           return "Keys";
    return "Other";
}

juce::StringArray LibraryScanner::detectTags(const juce::File& f)
{
    juce::StringArray tags;
    const auto name = f.getFileNameWithoutExtension().toLowerCase();

    if (name.contains("dark"))    tags.add("Dark");
    if (name.contains("trap"))    tags.add("Trap");
    if (name.contains("reggae"))  tags.add("Reggaeton");
    if (name.contains("afro"))    tags.add("Afrobeats");
    if (name.contains("808"))     tags.add("808");
    if (name.contains("wet"))     tags.add("Wet");
    if (name.contains("dry"))     tags.add("Dry");
    if (name.contains("hard"))    tags.add("Hard");
    if (name.contains("soft"))    tags.add("Soft");

    return tags;
}

// ─── LibraryScanner ──────────────────────────────────────────────────────────
LibraryScanner::LibraryScanner()
    : juce::Thread("NOCTRA_LibScanner")
{
}

LibraryScanner::~LibraryScanner()
{
    cancelAndWait();
}

void LibraryScanner::scan(const juce::File& folder,
                          ResultCallback    onResult,
                          CompleteCallback  onComplete)
{
    cancelAndWait();

    {
        juce::ScopedLock lk(cs_);
        scanRoot_         = folder;
        resultCallback_   = std::move(onResult);
        completeCallback_ = std::move(onComplete);
    }

    cancelled_.store(false);
    scanning_ .store(true);
    startThread();
}

void LibraryScanner::cancelAndWait()
{
    if (isThreadRunning())
    {
        cancelled_.store(true);
        stopThread(2000);
    }
    scanning_.store(false);
}

bool LibraryScanner::isScanning() const
{
    return scanning_.load();
}

void LibraryScanner::run()
{
    juce::File root;
    ResultCallback  onResult;
    CompleteCallback onComplete;

    {
        juce::ScopedLock lk(cs_);
        root       = scanRoot_;
        onResult   = resultCallback_;
        onComplete = completeCallback_;
    }

    if (!root.isDirectory())
    {
        scanning_.store(false);
        if (onComplete)
            juce::MessageManager::callAsync([onComplete]() { onComplete(0); });
        return;
    }

    int found = 0;

    for (auto it = juce::RangedDirectoryIterator(root, true, "*", juce::File::findFiles);
         it != juce::RangedDirectoryIterator();
         ++it)
    {
        if (threadShouldExit() || cancelled_.load()) break;

        const juce::File& f = it->getFile();
        if (!isSupportedAudio(f)) continue;

        ScanResult result;
        result.file     = f;
        result.category = detectCategory(f);
        result.tags     = detectTags(f);

        ++found;

        // Post to message thread
        if (onResult)
        {
            juce::MessageManager::callAsync([onResult, result]() { onResult(result); });
        }
    }

    const int totalFound = found;
    scanning_.store(false);

    if (onComplete)
        juce::MessageManager::callAsync([onComplete, totalFound]() { onComplete(totalFound); });
}
