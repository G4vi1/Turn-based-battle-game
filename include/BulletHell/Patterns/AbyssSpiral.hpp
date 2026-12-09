// Declares the warned radial-spiral attack.
#ifndef BULLET_HELL_PATTERNS_ABYSS_SPIRAL_HPP
#define BULLET_HELL_PATTERNS_ABYSS_SPIRAL_HPP

#include "BulletHell/AttackPattern.hpp"

class AbyssSpiral final : public TimedAttackPattern
{
public:
    AbyssSpiral();

private:
    void spawnWave(PatternContext& context) override;
    void resetPatternState() override;

    float angle = 0.0f;
};

#endif
