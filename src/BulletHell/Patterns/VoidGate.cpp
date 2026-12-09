// Builds descending bullet walls while leaving a randomly positioned gap.
#include "BulletHell/Patterns/VoidGate.hpp"
#include "BulletHell/PatternContext.hpp"
#include <algorithm>
#include <random>

namespace
{
constexpr float BULLET_SPEED = 120.0f;
constexpr float BULLET_SIZE = 20.0f;
constexpr int BULLET_DAMAGE = 5;
constexpr int GAP_WIDTH = 3;
}

VoidGate::VoidGate()
    : TimedAttackPattern(
          {PatternId::VoidGate, "Void Gate", 6, 11.0f, 320.0f, 200.0f},
          1.15f,
          BULLET_SIZE)
{
}

void VoidGate::spawnWave(PatternContext& context)
{
    const int columnCount = static_cast<int>(context.arenaWidth / BULLET_SIZE);
    std::uniform_int_distribution<int> gapChoice(
        0, std::max(0, columnCount - GAP_WIDTH));
    const int firstGapColumn = gapChoice(context.random);

    for (int column = 0; column < columnCount; ++column)
    {
        const bool isGap = column >= firstGapColumn &&
                           column < firstGapColumn + GAP_WIDTH;
        if (!isGap)
        {
            context.emitter.spawn(column * BULLET_SIZE,
                                  -BULLET_SIZE,
                                  0.0f,
                                  BULLET_SPEED,
                                  BULLET_SIZE,
                                  BULLET_DAMAGE);
        }
    }
}
