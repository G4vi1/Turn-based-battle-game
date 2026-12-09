// Alternates projectile spawns between the left and right arena edges.
#include "BulletHell/Patterns/AbyssalBarrage.hpp"
#include "BulletHell/PatternContext.hpp"
#include <random>

namespace
{
constexpr float BULLET_SPEED = 180.0f;
constexpr float BULLET_SIZE = 16.0f;
constexpr int BULLET_DAMAGE = 4;
}

AbyssalBarrage::AbyssalBarrage()
    : TimedAttackPattern(
          {PatternId::AbyssalBarrage, "Abyssal Barrage", 3, 9.0f, 350.0f, 220.0f},
          0.45f,
          BULLET_SIZE)
{
}

void AbyssalBarrage::spawnWave(PatternContext& context)
{
    std::uniform_real_distribution<float> verticalPosition(
        0.0f, context.arenaHeight - BULLET_SIZE);
    const float startX = spawnFromLeft ? -BULLET_SIZE : context.arenaWidth;
    const float speedX = spawnFromLeft ? BULLET_SPEED : -BULLET_SPEED;

    context.emitter.spawn(startX,
                          verticalPosition(context.random),
                          speedX,
                          0.0f,
                          BULLET_SIZE,
                          BULLET_DAMAGE);
    spawnFromLeft = !spawnFromLeft;
}

void AbyssalBarrage::resetPatternState()
{
    spawnFromLeft = true;
}
