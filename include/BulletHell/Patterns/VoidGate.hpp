// Declares the descending wall attack with a random safe opening.
#ifndef BULLET_HELL_PATTERNS_VOID_GATE_HPP
#define BULLET_HELL_PATTERNS_VOID_GATE_HPP

#include "BulletHell/AttackPattern.hpp"

class VoidGate final : public TimedAttackPattern
{
public:
    VoidGate();

private:
    void spawnWave(PatternContext& context) override;
};

#endif
