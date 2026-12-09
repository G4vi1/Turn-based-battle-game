// Declares the paired diagonal attack aimed at the Soul.
#ifndef BULLET_HELL_PATTERNS_FALLING_SCYTHES_HPP
#define BULLET_HELL_PATTERNS_FALLING_SCYTHES_HPP

#include "BulletHell/AttackPattern.hpp"

class FallingScythes final : public TimedAttackPattern
{
public:
    FallingScythes();

private:
    void spawnWave(PatternContext& context) override;
};

#endif
