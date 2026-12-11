#ifndef AUDIO_MANAGER_HPP
#define AUDIO_MANAGER_HPP

#include "Audio/AudioEvent.hpp"
#include <array>
#include <raylib.h>

class AudioManager
{
public:
    bool initialize();
    void play(AudioEvent event);
    void shutdown();
    ~AudioManager();

private:
    static constexpr std::size_t EVENT_COUNT =
        static_cast<std::size_t>(AudioEvent::Count);
    std::array<Sound, EVENT_COUNT> sounds{};
    std::array<bool, EVENT_COUNT> loaded{};
    std::array<double, EVENT_COUNT> lastPlayedAt{};
    double lastBulletHellSoundAt = -1000.0;
    int lastBulletHellPriority = 0;
    bool ready = false;
};

#endif
