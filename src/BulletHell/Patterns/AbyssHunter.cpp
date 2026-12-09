// Spawns projectiles that continuously steer toward the moving Soul.
#include "BulletHell/Patterns/AbyssHunter.hpp"
#include "BulletHell/PatternContext.hpp"
#include <random>

namespace
{
constexpr float BULLET_SPEED = 115.0f;
constexpr float BULLET_SIZE = 16.0f;
constexpr int BULLET_DAMAGE = 6;
}

AbyssHunter::AbyssHunter()
    : TimedAttackPattern(
          {PatternId::AbyssHunter, "Abyss Hunter", 8, 12.0f, 360.0f, 230.0f},
          0.90f,
          BULLET_SIZE)
{
}

void AbyssHunter::spawnWave(PatternContext& context)
{
    std::uniform_real_distribution<float> horizontalPosition(
        0.0f, context.arenaWidth - BULLET_SIZE);
    context.emitter.spawn(horizontalPosition(context.random),
                          -BULLET_SIZE,
                          0.0f,
                          BULLET_SPEED,
                          BULLET_SIZE,
                          BULLET_DAMAGE,
                          -1.0f,
                          true);
}
