// Centralizes construction of every concrete Bullet Hell attack.
#include "BulletHell/PatternRegistry.hpp"
#include "BulletHell/Patterns/AbyssHunter.hpp"
#include "BulletHell/Patterns/AbyssSpiral.hpp"
#include "BulletHell/Patterns/AbyssalBarrage.hpp"
#include "BulletHell/Patterns/DarkDownpour.hpp"
#include "BulletHell/Patterns/DreadMaze.hpp"
#include "BulletHell/Patterns/FallingLances.hpp"
#include "BulletHell/Patterns/FallingScythes.hpp"
#include "BulletHell/Patterns/ShadowRain.hpp"
#include "BulletHell/Patterns/TwinEclipse.hpp"
#include "BulletHell/Patterns/VoidGate.hpp"

std::unique_ptr<AttackPattern> PatternRegistry::create(PatternId id)
{
    switch (id)
    {
        case PatternId::ShadowRain:
            return std::make_unique<ShadowRain>();
        case PatternId::DarkDownpour:
            return std::make_unique<DarkDownpour>();
        case PatternId::AbyssalBarrage:
            return std::make_unique<AbyssalBarrage>();
        case PatternId::TwinEclipse:
            return std::make_unique<TwinEclipse>();
        case PatternId::AbyssSpiral:
            return std::make_unique<AbyssSpiral>();
        case PatternId::VoidGate:
            return std::make_unique<VoidGate>();
        case PatternId::FallingScythes:
            return std::make_unique<FallingScythes>();
        case PatternId::AbyssHunter:
            return std::make_unique<AbyssHunter>();
        case PatternId::FallingLances:
            return std::make_unique<FallingLances>();
        case PatternId::DreadMaze:
            return std::make_unique<DreadMaze>();
    }

    return nullptr;
}
