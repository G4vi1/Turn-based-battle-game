// Declares the side-to-side alternating barrage attack.
#ifndef BULLET_HELL_PATTERNS_ABYSSAL_BARRAGE_HPP
#define BULLET_HELL_PATTERNS_ABYSSAL_BARRAGE_HPP

#include "BulletHell/AttackPattern.hpp"

class AbyssalBarrage final : public TimedAttackPattern
{
public:
    AbyssalBarrage();

private:
    void spawnWave(PatternContext& context) override;
    void resetPatternState() override;

    bool spawnFromLeft = true;
};

#endif
