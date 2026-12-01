#include "EventBus.h"

EventBus::ListenerID EventBus::subscribe(NoctraEvent event, Callback callback)
{
    juce::ScopedLock sl(lock_);
    int key = static_cast<int>(event);
    ListenerID id = nextId_++;
    listeners_[key].push_back({ id, std::move(callback) });
    return id;
}

void EventBus::unsubscribe(NoctraEvent event, ListenerID id)
{
    if (id == InvalidID) return;
    juce::ScopedLock sl(lock_);
    int key = static_cast<int>(event);
    auto it = listeners_.find(key);
    if (it == listeners_.end()) return;
    auto& vec = it->second;
    vec.erase(std::remove_if(vec.begin(), vec.end(),
                             [id](const Listener& l) { return l.id == id; }),
              vec.end());
}

void EventBus::publish(NoctraEvent event, const juce::var& data)
{
    // Snapshot listeners so callbacks can re-subscribe/unsubscribe safely.
    std::vector<Listener> snap;
    {
        juce::ScopedLock sl(lock_);
        int key = static_cast<int>(event);
        auto it = listeners_.find(key);
        if (it != listeners_.end())
            snap = it->second;
    }
    for (auto& l : snap)
        l.cb(data);
}
