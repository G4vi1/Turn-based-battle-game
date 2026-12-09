// Spawns a steady rain of bullets at random horizontal positions.
#include "BulletHell/Patterns/ShadowRain.hpp"
#include "BulletHell/PatternContext.hpp"
#include <random>

namespace
{
constexpr float BULLET_SPEED = 140.0f;
constexpr float BULLET_SIZE = 14.0f;
constexpr int BULLET_DAMAGE = 3;
}

ShadowRain::ShadowRain()
    : TimedAttackPattern(
          {PatternId::ShadowRain, "Shadow Rain", 1, 8.0f, 400.0f, 250.0f},
          0.35f,
          BULLET_SIZE)
{
}

void ShadowRain::spawnWave(PatternContext& context)
{
    std::uniform_real_distribution<float> horizontalPosition(
        0.0f, context.arenaWidth - BULLET_SIZE);
    context.emitter.spawn(horizontalPosition(context.random),
                          -BULLET_SIZE,
                          0.0f,
                          BULLET_SPEED,
                          BULLET_SIZE,
                          BULLET_DAMAGE);
}
