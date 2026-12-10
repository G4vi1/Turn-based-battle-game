#ifndef AUDIO_EVENT_QUEUE_HPP
#define AUDIO_EVENT_QUEUE_HPP

#include "Audio/AudioEvent.hpp"
#include <vector>

class AudioEventQueue
{
public:
    void emit(AudioEvent event);
    std::vector<AudioEvent> consume();

private:
    std::vector<AudioEvent> events;
};

#endif
