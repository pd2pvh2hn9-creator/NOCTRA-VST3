#include "PresetManager.h"
#include "../../Core/NoctraProcessor.h"
#include "../../Core/StateManager.h"

juce::File PresetManager::getUserPresetsFolder()
{
    return juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
               .getChildFile("NOCTRA/Presets");
}

juce::File PresetManager::getFactoryPresetsFolder()
{
    return juce::File::getSpecialLocation(juce::File::commonApplicationDataDirectory)
               .getChildFile("NOCTRA/Factory Presets");
}

PresetManager::PresetManager()
{
    getUserPresetsFolder().createDirectory();
}

void PresetManager::scanPresets()
{
    presets_.clear();

    auto scanFolder = [this](const juce::File& folder, bool /*isFactory*/)
    {
        if (!folder.isDirectory()) return;

        for (auto& f : folder.findChildFiles(juce::File::findFiles, true, "*" + juce::String(kExtension)))
        {
            auto xml = juce::parseXML(f);
            if (!xml) continue;

            PresetInfo info;
            info.file     = f;
            info.name     = xml->getStringAttribute("name", f.getFileNameWithoutExtension());
            info.category = xml->getStringAttribute("category", "User");
            info.author   = xml->getStringAttribute("author", "Unknown");
            presets_.push_back(info);
        }
    };

    scanFolder(getFactoryPresetsFolder(), true);
    scanFolder(getUserPresetsFolder(),    false);
}

bool PresetManager::savePreset(NoctraProcessor* proc,
                                const juce::String& name,
                                const juce::String& category)
{
    if (!proc) return false;

    juce::MemoryBlock data;
    proc->getStateManager().getStateInformation(data);

    // Convert raw bytes → XML-safe base64
    juce::String b64 = juce::Base64::toBase64(data.getData(), data.getSize());

    auto xml = std::make_unique<juce::XmlElement>("NOCTRAPreset");
    xml->setAttribute("name",     name);
    xml->setAttribute("category", category);
    xml->setAttribute("author",   "User");
    xml->setAttribute("version",  "1.0");
    xml->setAttribute("state",    b64);

    juce::File outFile = getUserPresetsFolder()
                             .getChildFile(name + kExtension);

    return xml->writeTo(outFile);
}

bool PresetManager::loadPreset(int index, NoctraProcessor* proc)
{
    if (index < 0 || index >= (int)presets_.size()) return false;
    return loadPresetFile(presets_[index].file, proc);
}

bool PresetManager::loadPresetFile(const juce::File& file, NoctraProcessor* proc)
{
    if (!proc) return false;

    auto xml = juce::parseXML(file);
    if (!xml) return false;

    juce::String b64 = xml->getStringAttribute("state");
    if (b64.isEmpty()) return false;

    juce::MemoryOutputStream mos;
    juce::Base64::convertFromBase64(mos, b64);
    juce::MemoryBlock data(mos.getData(), mos.getDataSize());

    proc->getStateManager().setStateInformation(data.getData(), (int)data.getSize());
    return true;
}

int PresetManager::nextPreset() noexcept
{
    if (presets_.empty()) return currentIndex_;
    currentIndex_ = (currentIndex_ + 1) % (int)presets_.size();
    return currentIndex_;
}

int PresetManager::prevPreset() noexcept
{
    if (presets_.empty()) return currentIndex_;
    currentIndex_ = (currentIndex_ - 1 + (int)presets_.size()) % (int)presets_.size();
    return currentIndex_;
}
