// Spawns a dense rain with shorter intervals and greater bullet speed.
#include "BulletHell/Patterns/DarkDownpour.hpp"
#include "BulletHell/PatternContext.hpp"
#include <random>

namespace
{
constexpr float BULLET_SPEED = 190.0f;
constexpr float BULLET_SIZE = 12.0f;
constexpr int BULLET_DAMAGE = 4;
}

DarkDownpour::DarkDownpour()
    : TimedAttackPattern(
          {PatternId::DarkDownpour, "Dark Downpour", 2, 10.0f, 400.0f, 250.0f},
          0.22f,
          BULLET_SIZE)
{
}

void DarkDownpour::spawnWave(PatternContext& context)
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
