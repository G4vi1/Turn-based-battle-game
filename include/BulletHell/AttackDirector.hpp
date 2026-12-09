// Declares the selector that runs the scripted order before random selection.
#ifndef BULLET_HELL_ATTACK_DIRECTOR_HPP
#define BULLET_HELL_ATTACK_DIRECTOR_HPP

#include "BulletHell/AttackPattern.hpp"
#include <cstddef>
#include <random>
#include <vector>

class AttackDirector
{
public:
    explicit AttackDirector(const std::vector<PatternId>& scriptedOrder);

    bool hasPatterns() const;
    PatternId next();
    void reset();

private:
    std::vector<PatternId> scriptedOrder;
    std::size_t scriptedIndex = 0;
    std::mt19937 random;
};

#endif
