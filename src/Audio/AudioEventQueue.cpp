#include "Audio/AudioEventQueue.hpp"
#include <utility>

void AudioEventQueue::emit(AudioEvent event)
{
    events.push_back(event);
}

std::vector<AudioEvent> AudioEventQueue::consume()
{
    std::vector<AudioEvent> pending = std::move(events);
    events.clear();
    return pending;
}
