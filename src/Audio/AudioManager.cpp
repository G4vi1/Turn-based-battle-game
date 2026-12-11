#include "Audio/AudioManager.hpp"
#include <algorithm>

namespace
{
struct SoundDefinition
{
    AudioEvent event;
    const char* path;
    float volume;
    double minimumInterval;
    int bulletHellPriority;
};

constexpr SoundDefinition DEFINITIONS[] = {
    {AudioEvent::MenuMove, "resources/audio/sfx/ui_move.wav", 0.35f, 0.07, 0},
    {AudioEvent::Confirm, "resources/audio/sfx/ui_confirm.wav", 0.45f, 0.0, 0},
    {AudioEvent::Cancel, "resources/audio/sfx/ui_cancel.wav", 0.45f, 0.0, 0},
    {AudioEvent::SoulShoot, "resources/audio/sfx/soul_shoot_blaster.ogg", 0.16f, 0.28, 1},
    {AudioEvent::ProjectileDestroyed, "resources/audio/sfx/projectile_break.wav", 0.14f, 0.16, 2},
    {AudioEvent::ProjectileBlocked, "resources/audio/sfx/projectile_blocked.ogg", 0.20f, 0.20, 3},
    {AudioEvent::HeroDamaged, "resources/audio/sfx/hero_damage_heavy.ogg", 0.42f, 0.32, 4},
    {AudioEvent::SoulAwakened, "resources/audio/sfx/soul_awaken.wav", 0.42f, 0.0, 0},
    {AudioEvent::SkillUsed, "resources/audio/sfx/ui_confirm.wav", 0.35f, 0.0, 0},
    {AudioEvent::Heal, "resources/audio/sfx/heal.wav", 0.55f, 0.0, 0},
    {AudioEvent::ItemUsed, "resources/audio/sfx/heal.wav", 0.45f, 0.0, 0},
    {AudioEvent::Defend, "resources/audio/sfx/defend.wav", 0.50f, 0.0, 0},
    {AudioEvent::BulletHellStarted, "resources/audio/sfx/restart.wav", 0.22f, 0.0, 2},
    {AudioEvent::Victory, "resources/audio/sfx/victory.wav", 0.75f, 0.0, 0},
    {AudioEvent::GameOver, "resources/audio/sfx/game_over_heavy.ogg", 1.0f, 0.0, 0},
    {AudioEvent::Restart, "resources/audio/sfx/restart.wav", 0.55f, 0.0, 0},
};

const SoundDefinition* findDefinition(AudioEvent event)
{
    for (const SoundDefinition& definition : DEFINITIONS)
    {
        if (definition.event == event) return &definition;
    }
    return nullptr;
}
}

bool AudioManager::initialize()
{
    InitAudioDevice();
    ready = IsAudioDeviceReady();
    if (!ready) return false;

    lastPlayedAt.fill(-1000.0);
    lastBulletHellSoundAt = -1000.0;
    lastBulletHellPriority = 0;
    for (const SoundDefinition& definition : DEFINITIONS)
    {
        const std::size_t index = static_cast<std::size_t>(definition.event);
        sounds[index] = LoadSound(definition.path);
        loaded[index] = IsSoundValid(sounds[index]);
        if (loaded[index]) SetSoundVolume(sounds[index], definition.volume);
    }
    return true;
}

void AudioManager::play(AudioEvent event)
{
    if (!ready) return;
    const std::size_t index = static_cast<std::size_t>(event);
    if (index >= EVENT_COUNT || !loaded[index]) return;

    const SoundDefinition* definition = findDefinition(event);
    const double now = GetTime();
    if (definition != nullptr && now - lastPlayedAt[index] < definition->minimumInterval)
    {
        return;
    }

    if (definition != nullptr && definition->bulletHellPriority > 0)
    {
        constexpr double mixWindow = 0.12;
        if (now - lastBulletHellSoundAt < mixWindow &&
            definition->bulletHellPriority <= lastBulletHellPriority)
        {
            return;
        }

        if (now - lastBulletHellSoundAt < mixWindow)
        {
            for (const SoundDefinition& other : DEFINITIONS)
            {
                if (other.bulletHellPriority > 0 &&
                    other.bulletHellPriority < definition->bulletHellPriority &&
                    loaded[static_cast<std::size_t>(other.event)])
                {
                    StopSound(sounds[static_cast<std::size_t>(other.event)]);
                }
            }
        }
        lastBulletHellSoundAt = now;
        lastBulletHellPriority = definition->bulletHellPriority;
    }
    PlaySound(sounds[index]);
    lastPlayedAt[index] = now;
}

void AudioManager::shutdown()
{
    if (!ready) return;
    for (std::size_t index = 0; index < EVENT_COUNT; ++index)
    {
        if (loaded[index]) UnloadSound(sounds[index]);
        loaded[index] = false;
    }
    CloseAudioDevice();
    ready = false;
    lastBulletHellSoundAt = -1000.0;
    lastBulletHellPriority = 0;
}

AudioManager::~AudioManager()
{
    shutdown();
}
