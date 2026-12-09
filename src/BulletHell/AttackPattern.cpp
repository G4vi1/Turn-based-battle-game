// Implements timing, warning, completion, and reset behavior for timed attacks.
#include "BulletHell/AttackPattern.hpp"
#include "BulletHell/PatternContext.hpp"
#include <algorithm>

TimedAttackPattern::TimedAttackPattern(PatternMetadata metadata,
                                       float spawnInterval,
                                       float minimumBulletSize)
    : metadata(metadata),
      spawnInterval(spawnInterval),
      minimumBulletSize(minimumBulletSize)
{
}

const PatternMetadata& TimedAttackPattern::getMetadata() const
{
    return metadata;
}

void TimedAttackPattern::start(PatternContext& context)
{
    reset();
    active = metadata.duration > 0.0f && spawnInterval > 0.0f &&
             context.arenaWidth >= minimumBulletSize &&
             context.arenaHeight >= minimumBulletSize;
    warningTimeRemaining = active ? metadata.warningDuration : 0.0f;
}

void TimedAttackPattern::update(PatternContext& context, float deltaTime)
{
    if (!active || deltaTime <= 0.0f)
    {
        return;
    }

    const float warningTime = std::min(deltaTime, warningTimeRemaining);
    warningTimeRemaining -= warningTime;
    deltaTime -= warningTime;

    if (deltaTime <= 0.0f)
    {
        return;
    }

    const float remainingTime = metadata.duration - elapsedTime;
    const float timeToProcess = std::min(deltaTime, remainingTime);
    elapsedTime += timeToProcess;
    timeSinceLastSpawn += timeToProcess;

    while (timeSinceLastSpawn >= spawnInterval)
    {
        spawnWave(context);
        timeSinceLastSpawn -= spawnInterval;
    }

    if (elapsedTime >= metadata.duration)
    {
        active = false;
    }
}

bool TimedAttackPattern::isFinished() const
{
    return !active;
}

void TimedAttackPattern::reset()
{
    elapsedTime = 0.0f;
    timeSinceLastSpawn = 0.0f;
    warningTimeRemaining = 0.0f;
    active = false;
    resetPatternState();
}

float TimedAttackPattern::getWarningTimeRemaining() const
{
    return warningTimeRemaining;
}

void TimedAttackPattern::resetPatternState()
{
}
