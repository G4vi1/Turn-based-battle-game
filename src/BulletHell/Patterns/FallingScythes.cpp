// Aims two diagonal projectiles at the Soul's position for each volley.
#include "BulletHell/Patterns/FallingScythes.hpp"
#include "BulletHell/PatternContext.hpp"
#include <cmath>

namespace
{
constexpr float BULLET_SPEED = 170.0f;
constexpr float BULLET_SIZE = 15.0f;
constexpr int BULLET_DAMAGE = 6;
}

FallingScythes::FallingScythes()
    : TimedAttackPattern(
          {PatternId::FallingScythes, "Falling Scythes", 7, 10.0f, 350.0f, 220.0f},
          0.55f,
          BULLET_SIZE)
{
}

void FallingScythes::spawnWave(PatternContext& context)
{
    const float targetX = context.soul.getX() + context.soul.getSize() / 2.0f;
    const float targetY = context.soul.getY() + context.soul.getSize() / 2.0f;
    const float startY = -BULLET_SIZE;
    const float offsetY = targetY - (startY + BULLET_SIZE / 2.0f);

    for (const float startX : {-BULLET_SIZE, context.arenaWidth})
    {
        const float offsetX = targetX - (startX + BULLET_SIZE / 2.0f);
        const float distance = std::hypot(offsetX, offsetY);
        const float speedScale = distance > 0.0f ? BULLET_SPEED / distance : 0.0f;
        context.emitter.spawn(startX,
                              startY,
                              offsetX * speedScale,
                              offsetY * speedScale,
                              BULLET_SIZE,
                              BULLET_DAMAGE);
    }
}
