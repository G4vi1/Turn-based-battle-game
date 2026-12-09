// Selects attacks from the easy-to-hard script and then from the full set.
#include "BulletHell/AttackDirector.hpp"

AttackDirector::AttackDirector(const std::vector<PatternId>& scriptedOrder)
    : scriptedOrder(scriptedOrder),
      random(std::random_device{}())
{
}

bool AttackDirector::hasPatterns() const
{
    return !scriptedOrder.empty();
}

PatternId AttackDirector::next()
{
    if (scriptedIndex < scriptedOrder.size())
    {
        return scriptedOrder[scriptedIndex++];
    }

    std::uniform_int_distribution<std::size_t> choice(
        0, scriptedOrder.size() - 1);
    return scriptedOrder[choice(random)];
}

void AttackDirector::reset()
{
    scriptedIndex = 0;
}
