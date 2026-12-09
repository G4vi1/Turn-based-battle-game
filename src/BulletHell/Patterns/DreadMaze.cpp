// Creates repeated walls whose safe opening shifts across the arena.
#include "BulletHell/Patterns/DreadMaze.hpp"
#include "BulletHell/PatternContext.hpp"
#include <algorithm>

namespace
{
constexpr float BULLET_SPEED = 85.0f;
constexpr float BULLET_SIZE = 18.0f;
constexpr int BULLET_DAMAGE = 7;
constexpr int GAP_WIDTH = 3;
}

DreadMaze::DreadMaze()
    : TimedAttackPattern(
          {PatternId::DreadMaze, "Dread Maze", 10, 12.0f, 300.0f, 190.0f},
          0.75f,
          BULLET_SIZE)
{
}

void DreadMaze::spawnWave(PatternContext& context)
{
    const int columnCount = static_cast<int>(context.arenaWidth / BULLET_SIZE);
    const int maximumGapStart = std::max(0, columnCount - GAP_WIDTH);
    const int gapStart = mazeOffset % (maximumGapStart + 1);

    for (int column = 0; column < columnCount; ++column)
    {
        const bool isGap = column >= gapStart && column < gapStart + GAP_WIDTH;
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

    mazeOffset += columnCount / 3 + 1;
}

void DreadMaze::resetPatternState()
{
    mazeOffset = 0;
}
