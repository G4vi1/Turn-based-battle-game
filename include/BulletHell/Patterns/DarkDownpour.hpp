// Declares the faster and denser vertical-rain attack.
#ifndef BULLET_HELL_PATTERNS_DARK_DOWNPOUR_HPP
#define BULLET_HELL_PATTERNS_DARK_DOWNPOUR_HPP

#include "BulletHell/AttackPattern.hpp"

class DarkDownpour final : public TimedAttackPattern
{
public:
    DarkDownpour();

private:
    void spawnWave(PatternContext& context) override;
};

#endif
