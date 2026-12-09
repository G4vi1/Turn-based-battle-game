// Declares the introductory vertical-rain attack.
#ifndef BULLET_HELL_PATTERNS_SHADOW_RAIN_HPP
#define BULLET_HELL_PATTERNS_SHADOW_RAIN_HPP

#include "BulletHell/AttackPattern.hpp"

class ShadowRain final : public TimedAttackPattern
{
public:
    ShadowRain();

private:
    void spawnWave(PatternContext& context) override;
};

#endif
