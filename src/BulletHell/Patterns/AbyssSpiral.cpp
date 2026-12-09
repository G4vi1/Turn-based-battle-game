// Emits rotating projectiles from the center after a visual warning period.
#include "BulletHell/Patterns/AbyssSpiral.hpp"
#include "BulletHell/PatternContext.hpp"
#include <cmath>

namespace
{
constexpr float BULLET_SPEED = 150.0f;
constexpr float BULLET_SIZE = 10.0f;
constexpr int BULLET_DAMAGE = 4;
}

AbyssSpiral::AbyssSpiral()
    : TimedAttackPattern(
          {PatternId::AbyssSpiral, "Abyss Spiral", 5, 12.0f, 380.0f, 240.0f, 3.0f},
          0.18f,
          BULLET_SIZE)
{
}

void AbyssSpiral::spawnWave(PatternContext& context)
{
    const float centerX = (context.arenaWidth - BULLET_SIZE) / 2.0f;
    const float centerY = (context.arenaHeight - BULLET_SIZE) / 2.0f;
    context.emitter.spawn(centerX,
                          centerY,
                          std::cos(angle) * BULLET_SPEED,
                          std::sin(angle) * BULLET_SPEED,
                          BULLET_SIZE,
                          BULLET_DAMAGE);
    angle += 0.55f;
}

void AbyssSpiral::resetPatternState()
{
    angle = 0.0f;
}
