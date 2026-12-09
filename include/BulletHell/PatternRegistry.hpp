// Declares the factory that converts a PatternId into an attack instance.
#ifndef BULLET_HELL_PATTERN_REGISTRY_HPP
#define BULLET_HELL_PATTERN_REGISTRY_HPP

#include "BulletHell/AttackPattern.hpp"
#include <memory>

class PatternRegistry
{
public:
    static std::unique_ptr<AttackPattern> create(PatternId id);
};

#endif
