// Declares the synchronized crossfire attack.
#ifndef BULLET_HELL_PATTERNS_TWIN_ECLIPSE_HPP
#define BULLET_HELL_PATTERNS_TWIN_ECLIPSE_HPP

#include "BulletHell/AttackPattern.hpp"

class TwinEclipse final : public TimedAttackPattern
{
public:
    TwinEclipse();

private:
    void spawnWave(PatternContext& context) override;
};

#endif
