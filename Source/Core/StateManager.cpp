#include "StateManager.h"
#include "NoctraProcessor.h"

const juce::Identifier StateManager::RootID        { "NoctraState" };
const juce::Identifier StateManager::PresetNameAttr{ "presetName"  };

StateManager::StateManager(NoctraProcessor& owner)
    : owner_(owner),
      root_(RootID)
{
    root_.setProperty(PresetNameAttr, currentPresetName_, nullptr);
}

void StateManager::getStateInformation(juce::MemoryBlock& dest)
{
    // Copy APVTS parameters into our root tree.
    auto apvtsState = owner_.getAPVTS().copyState();
    root_.removeChild(root_.getChildWithName("Parameters"), nullptr);
    root_.addChild(apvtsState, 0, nullptr);
    root_.setProperty(PresetNameAttr, currentPresetName_, nullptr);

    juce::MemoryOutputStream mos(dest, true);
    root_.writeToStream(mos);
}

void StateManager::setStateInformation(const void* data, int sizeInBytes)
{
    juce::MemoryInputStream mis(data, (size_t)sizeInBytes, false);
    auto loaded = juce::ValueTree::readFromStream(mis);
    if (!loaded.isValid()) return;

    root_ = loaded;
    currentPresetName_ = root_.getProperty(PresetNameAttr, "Init");

    // Restore APVTS parameters.
    auto params = root_.getChildWithName("Parameters");
    if (params.isValid())
        owner_.getAPVTS().replaceState(params);
}

void StateManager::newProject()
{
    root_ = juce::ValueTree(RootID);
    root_.setProperty(PresetNameAttr, "Init", nullptr);
    currentPresetName_ = "Init";
}

bool StateManager::loadProject(const juce::File& file)
{
    if (!file.existsAsFile()) return false;
    juce::FileInputStream fis(file);
    if (fis.failedToOpen()) return false;
    auto loaded = juce::ValueTree::readFromStream(fis);
    if (!loaded.isValid() || loaded.getType() != RootID) return false;
    setStateInformation(nullptr, 0); // reset first
    root_ = loaded;
    currentPresetName_ = root_.getProperty(PresetNameAttr, file.getFileNameWithoutExtension());
    return true;
}

bool StateManager::saveProject(const juce::File& file)
{
    juce::MemoryBlock mb;
    getStateInformation(mb);
    return file.replaceWithData(mb.getData(), mb.getSize());
}

bool StateManager::loadPreset(const juce::File& file)
{
    return loadProject(file); // same format for now
}

bool StateManager::savePreset(const juce::File& file, const juce::String& name)
{
    currentPresetName_ = name;
    return saveProject(file);
}

juce::ValueTree StateManager::getDrumPatterns()
{
    return getOrCreateChild("DrumPatterns");
}

juce::ValueTree StateManager::getSongArrangement()
{
    return getOrCreateChild("SongArrangement");
}

juce::ValueTree StateManager::getBeatDNAState()
{
    return getOrCreateChild("BeatDNA");
}

juce::ValueTree StateManager::getMixerState()
{
    return getOrCreateChild("Mixer");
}

juce::ValueTree StateManager::getOrCreateChild(const juce::Identifier& id)
{
    auto child = root_.getChildWithName(id);
    if (!child.isValid())
    {
        child = juce::ValueTree(id);
        root_.addChild(child, -1, nullptr);
    }
    return child;
}
