// Fires paired projectiles inward from both horizontal arena edges.
#include "BulletHell/Patterns/TwinEclipse.hpp"
#include "BulletHell/PatternContext.hpp"
#include <random>

namespace
{
constexpr float BULLET_SPEED = 155.0f;
constexpr float BULLET_SIZE = 13.0f;
constexpr int BULLET_DAMAGE = 4;
}

TwinEclipse::TwinEclipse()
    : TimedAttackPattern(
          {PatternId::TwinEclipse, "Twin Eclipse", 4, 11.0f, 380.0f, 230.0f},
          0.65f,
          BULLET_SIZE)
{
}

void TwinEclipse::spawnWave(PatternContext& context)
{
    std::uniform_real_distribution<float> verticalPosition(
        0.0f, context.arenaHeight - BULLET_SIZE);
    const float spawnY = verticalPosition(context.random);

    context.emitter.spawn(-BULLET_SIZE, spawnY, BULLET_SPEED, 0.0f,
                          BULLET_SIZE, BULLET_DAMAGE);
    context.emitter.spawn(context.arenaWidth, spawnY, -BULLET_SPEED, 0.0f,
                          BULLET_SIZE, BULLET_DAMAGE);
}
