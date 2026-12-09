// Defines the common lifecycle and metadata shared by every Bullet Hell attack.
#ifndef BULLET_HELL_ATTACK_PATTERN_HPP
#define BULLET_HELL_ATTACK_PATTERN_HPP

#include <string>

struct PatternContext;

enum class PatternId
{
    ShadowRain,
    DarkDownpour,
    AbyssalBarrage,
    TwinEclipse,
    AbyssSpiral,
    VoidGate,
    FallingScythes,
    AbyssHunter,
    FallingLances,
    DreadMaze
};

struct PatternMetadata
{
    PatternId id;
    std::string name;
    int difficulty;
    float duration;
    float arenaWidth;
    float arenaHeight;
    float warningDuration = 0.0f;
};

class AttackPattern
{
public:
    virtual ~AttackPattern() = default;

    virtual const PatternMetadata& getMetadata() const = 0;
    virtual void start(PatternContext& context) = 0;
    virtual void update(PatternContext& context, float deltaTime) = 0;
    virtual bool isFinished() const = 0;
    virtual void reset() = 0;
    virtual float getWarningTimeRemaining() const = 0;
};

// Implements the lifecycle shared by time-based patterns. Individual attacks
// only implement their wave shape and any state unique to that shape.
class TimedAttackPattern : public AttackPattern
{
public:
    TimedAttackPattern(PatternMetadata metadata,
                       float spawnInterval,
                       float minimumBulletSize);

    const PatternMetadata& getMetadata() const override;
    void start(PatternContext& context) override;
    void update(PatternContext& context, float deltaTime) override;
    bool isFinished() const override;
    void reset() override;
    float getWarningTimeRemaining() const override;

protected:
    virtual void spawnWave(PatternContext& context) = 0;
    virtual void resetPatternState();

private:
    PatternMetadata metadata;
    float spawnInterval;
    float minimumBulletSize;
    float elapsedTime = 0.0f;
    float timeSinceLastSpawn = 0.0f;
    float warningTimeRemaining = 0.0f;
    bool active = false;
};

#endif
