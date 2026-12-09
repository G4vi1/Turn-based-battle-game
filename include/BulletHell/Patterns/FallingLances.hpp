// Declares the fast vertical-lance attack.
#ifndef BULLET_HELL_PATTERNS_FALLING_LANCES_HPP
#define BULLET_HELL_PATTERNS_FALLING_LANCES_HPP

#include "BulletHell/AttackPattern.hpp"

class FallingLances final : public TimedAttackPattern
{
public:
    FallingLances();

private:
    void spawnWave(PatternContext& context) override;
};

#endif
