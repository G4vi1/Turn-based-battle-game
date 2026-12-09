// Declares the shifting-gap maze attack.
#ifndef BULLET_HELL_PATTERNS_DREAD_MAZE_HPP
#define BULLET_HELL_PATTERNS_DREAD_MAZE_HPP

#include "BulletHell/AttackPattern.hpp"

class DreadMaze final : public TimedAttackPattern
{
public:
    DreadMaze();

private:
    void spawnWave(PatternContext& context) override;
    void resetPatternState() override;

    int mazeOffset = 0;
};

#endif
