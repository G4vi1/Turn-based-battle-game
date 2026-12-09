// Declares the homing-projectile attack.
#ifndef BULLET_HELL_PATTERNS_ABYSS_HUNTER_HPP
#define BULLET_HELL_PATTERNS_ABYSS_HUNTER_HPP

#include "BulletHell/AttackPattern.hpp"

class AbyssHunter final : public TimedAttackPattern
{
public:
    AbyssHunter();

private:
    void spawnWave(PatternContext& context) override;
};

#endif
