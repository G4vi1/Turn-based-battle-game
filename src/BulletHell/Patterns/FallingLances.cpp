// Drops tall, fast projectiles from random positions above the arena.
#include "BulletHell/Patterns/FallingLances.hpp"
#include "BulletHell/PatternContext.hpp"
#include <random>

namespace
{
constexpr float BULLET_SPEED = 240.0f;
constexpr float BULLET_SIZE = 12.0f;
constexpr int BULLET_DAMAGE = 8;
}

FallingLances::FallingLances()
    : TimedAttackPattern(
          {PatternId::FallingLances, "Falling Lances", 9, 10.0f, 280.0f, 200.0f},
          0.80f,
          BULLET_SIZE)
{
}

void FallingLances::spawnWave(PatternContext& context)
{
    const float lanceHeight = BULLET_SIZE * 5.0f;
    std::uniform_real_distribution<float> horizontalPosition(
        0.0f, context.arenaWidth - BULLET_SIZE);
    context.emitter.spawn(horizontalPosition(context.random),
                          -lanceHeight,
                          0.0f,
                          BULLET_SPEED,
                          BULLET_SIZE,
                          BULLET_DAMAGE,
                          lanceHeight);
}
