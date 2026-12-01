#include "SoundLibrary.h"

void SoundLibrary::addScanFolder(const juce::File& folder)
{
    if (folder.isDirectory())
        scanFolders_.push_back(folder);
}

void SoundLibrary::scan()
{
    entries_.clear();
    for (const auto& folder : scanFolders_)
        scanFolder(folder);
}

void SoundLibrary::scanFolder(const juce::File& folder)
{
    static const juce::StringArray kExts{ ".wav",".aif",".aiff",".flac",".ogg" };

    for (auto& f : folder.findChildFiles(juce::File::findFiles, true, "*"))
    {
        if (!kExts.contains(f.getFileExtension().toLowerCase()))
            continue;

        SoundEntry e;
        e.name     = f.getFileNameWithoutExtension();
        e.file     = f;
        e.category = detectCategory(f);
        entries_.push_back(e);
    }
}

juce::String SoundLibrary::detectCategory(const juce::File& f)
{
    // Heuristic from filename / parent folder
    juce::String lower = f.getFileNameWithoutExtension().toLowerCase()
                         + " " + f.getParentDirectory().getFileName().toLowerCase();

    if (lower.containsAnyOf("kick kik bd bass drum"))   return "Kick";
    if (lower.containsAnyOf("snare sn clap"))           return "Snare";
    if (lower.containsAnyOf("hihat hh cymbal"))         return "HiHat";
    if (lower.containsAnyOf("808 sub bass"))            return "808";
    if (lower.containsAnyOf("loop break"))              return "Loop";
    if (lower.containsAnyOf("pad atmo chord"))          return "Pad";
    if (lower.containsAnyOf("vocal vox voice"))         return "Vocal";
    return "FX";
}

std::vector<const SoundEntry*> SoundLibrary::search(const juce::String& text,
                                                      const juce::String& category) const
{
    std::vector<const SoundEntry*> results;
    juce::String ltext = text.toLowerCase();

    for (const auto& e : entries_)
    {
        bool catMatch = category.isEmpty() || e.category == category;
        bool txtMatch = ltext.isEmpty()
                        || e.name.toLowerCase().contains(ltext)
                        || e.tags.toLowerCase().contains(ltext);

        if (catMatch && txtMatch)
            results.push_back(&e);
    }
    return results;
}

void SoundLibrary::saveSettings() const
{
    auto settingsFile = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                            .getChildFile("NOCTRA/library_paths.txt");
    settingsFile.getParentDirectory().createDirectory();
    juce::StringArray paths;
    for (const auto& f : scanFolders_)
        paths.add(f.getFullPathName());
    settingsFile.replaceWithText(paths.joinIntoString("\n"));
}

void SoundLibrary::loadSettings()
{
    auto settingsFile = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                            .getChildFile("NOCTRA/library_paths.txt");
    if (!settingsFile.existsAsFile()) return;

    juce::StringArray lines;
    lines.addLines(settingsFile.loadFileAsString());
    for (const auto& line : lines)
    {
        juce::File f(line.trim());
        if (f.isDirectory())
            scanFolders_.push_back(f);
    }
}

void SoundLibrary::scanFactoryLibrary(const juce::File& resourcesSamplesDir)
{
    if (!resourcesSamplesDir.isDirectory())
        return;

    // Don't add the same path twice (e.g. if loadSettings() already added it)
    for (const auto& f : scanFolders_)
        if (f == resourcesSamplesDir)
        {
            scan(); // still re-scan in case new files arrived
            return;
        }

    // Prepend factory dir so factory samples appear first in search results
    scanFolders_.insert(scanFolders_.begin(), resourcesSamplesDir);
    scan();
}
