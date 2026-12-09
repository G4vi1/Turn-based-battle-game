// Groups the arena services and state that an active pattern may access.
#ifndef BULLET_HELL_PATTERN_CONTEXT_HPP
#define BULLET_HELL_PATTERN_CONTEXT_HPP

#include "BulletHell/BulletEmitter.hpp"
#include "BulletHell/Soul.hpp"
#include <random>

struct PatternContext
{
    BulletEmitter& emitter;
    const Soul& soul;
    float arenaWidth;
    float arenaHeight;
    std::mt19937& random;
};

#endif
