// Executes the active pattern lifecycle and resolves projectile simulation.
#include "BulletHell/Arena.hpp"
#include "BulletHell/BulletEmitter.hpp"
#include "BulletHell/PatternContext.hpp"
#include "Audio/AudioEventQueue.hpp"
#include <algorithm>
#include <utility>

Arena::Arena(float width, float height, AudioEventQueue* audioEvents)
    : width(width),
      height(height),
      defaultWidth(width),
      defaultHeight(height),
      soul(0.0f, 0.0f, 0.0f),
      damageTaken(0),
      hitInvincibilityDuration(0.5f),
      random(std::random_device{}()),
      audioEvents(audioEvents)
{
}

void Arena::placeSoul(float startX, float startY, float speed)
{
    const SoulMode mode = soul.getMode();
    soul = Soul(startX, startY, speed);
    soul.setMode(mode);
}

void Arena::moveSoulUp(float deltaTime)
{
    soul.moveUp(deltaTime);
    soul.keepInsideRoom(width, height);
}

void Arena::moveSoulDown(float deltaTime)
{
    soul.moveDown(deltaTime);
    soul.keepInsideRoom(width, height);
}

void Arena::moveSoulLeft(float deltaTime)
{
    soul.moveLeft(deltaTime);
    soul.keepInsideRoom(width, height);
}

void Arena::moveSoulRight(float deltaTime)
{
    soul.moveRight(deltaTime);
    soul.keepInsideRoom(width, height);
}

void Arena::startPattern(std::unique_ptr<AttackPattern> pattern)
{
    bullets.clear();
    soulProjectiles.clear();
    targets.clear();
    shotCooldownRemaining = 0.0f;
    targetSpawnTimer = 0.7f;
    damageTaken = 0;
    width = pattern->getMetadata().arenaWidth;
    height = pattern->getMetadata().arenaHeight;
    soul.keepInsideRoom(width, height);
    activePattern = std::move(pattern);

    BulletEmitter emitter(bullets);
    PatternContext context{emitter, soul, width, height, random};
    activePattern->start(context);

    if (activePattern->isFinished())
    {
        reset();
    }
}

void Arena::setSoulMode(SoulMode mode)
{
    soul.setMode(mode);
}

void Arena::setSoulDirection(SoulDirection direction)
{
    soul.setDirection(direction);
}

bool Arena::shoot()
{
    if (!soul.canShoot() || shotCooldownRemaining > 0.0f || activePattern == nullptr)
    {
        return false;
    }

    constexpr float projectileSize = 6.0f;
    constexpr float projectileSpeed = 360.0f;
    float projectileX = soul.getX() + soul.getSize() / 2.0f - projectileSize / 2.0f;
    float projectileY = soul.getY() + soul.getSize() / 2.0f - projectileSize / 2.0f;
    float speedX = 0.0f;
    float speedY = 0.0f;

    switch (soul.getDirection())
    {
        case SoulDirection::Up:
            projectileY = soul.getY() - projectileSize;
            speedY = -projectileSpeed;
            break;
        case SoulDirection::Down:
            projectileY = soul.getY() + soul.getSize();
            speedY = projectileSpeed;
            break;
        case SoulDirection::Left:
            projectileX = soul.getX() - projectileSize;
            speedX = -projectileSpeed;
            break;
        case SoulDirection::Right:
            projectileX = soul.getX() + soul.getSize();
            speedX = projectileSpeed;
            break;
    }

    soulProjectiles.emplace_back(projectileX, projectileY, speedX, speedY,
                                 width, height);
    shotCooldownRemaining = 0.18f;
    if (audioEvents != nullptr) audioEvents->emit(AudioEvent::SoulShoot);
    return true;
}

void Arena::update(float deltaTime)
{
    soul.updateInvincibility(deltaTime);
    shotCooldownRemaining = std::max(0.0f, shotCooldownRemaining - deltaTime);

    if (activePattern != nullptr)
    {
        BulletEmitter emitter(bullets);
        PatternContext context{emitter, soul, width, height, random};
        activePattern->update(context, deltaTime);
    }

    if (soul.canShoot() && activePattern != nullptr &&
        activePattern->getWarningTimeRemaining() <= 0.0f)
    {
        targetSpawnTimer -= deltaTime;
        if (targetSpawnTimer <= 0.0f)
        {
            std::uniform_real_distribution<float> position(0.0f, width - 24.0f);
            targets.emplace_back(position(random), -24.0f, 80.0f, 24.0f, 5);
            targetSpawnTimer = 0.85f;
        }
    }

    for (Bullet& bullet : bullets)
    {
        bullet.update(deltaTime, soul);

        // A bullet can damage the Soul once before being removed.
        if (soul.canTakeDamage() && bullet.collidesWith(soul))
        {
            damageTaken += bullet.getDamage();
            bullet.deactivate();
            soul.startInvincibility(hitInvincibilityDuration);
        }
    }

    for (SoulProjectile& projectile : soulProjectiles)
    {
        projectile.update(deltaTime);

        // Dark obstacles absorb the shot but remain in the arena.
        for (const Target& target : targets)
        {
            if (projectile.collidesWith(target))
            {
                projectile.deactivate();
                if (audioEvents != nullptr)
                {
                    audioEvents->emit(AudioEvent::ProjectileBlocked);
                }
                break;
            }
        }

        if (!projectile.isActive()) continue;

        for (Bullet& bullet : bullets)
        {
            if (projectile.collidesWith(bullet))
            {
                bullet.deactivate();
                projectile.deactivate();
                if (audioEvents != nullptr)
                {
                    audioEvents->emit(AudioEvent::ProjectileDestroyed);
                }
                break;
            }
        }
    }

    for (Target& target : targets)
    {
        target.update(deltaTime);
        if (soul.canTakeDamage() && target.collidesWith(soul))
        {
            damageTaken += target.getDamage();
            target.deactivate();
            soul.startInvincibility(hitInvincibilityDuration);
        }
    }

    bullets.erase(
        std::remove_if(bullets.begin(),
                       bullets.end(),
                       [this](const Bullet& bullet)
                       {
                           return !bullet.isActive() ||
                                  bullet.isOutsideArena(width, height);
                       }),
        bullets.end());

    soulProjectiles.erase(
        std::remove_if(soulProjectiles.begin(), soulProjectiles.end(),
                       [](const SoulProjectile& projectile)
                       { return !projectile.isActive() || projectile.isOutsideArena(); }),
        soulProjectiles.end());
    targets.erase(
        std::remove_if(targets.begin(), targets.end(),
                       [this](const Target& target)
                       { return !target.isActive() || target.isOutsideArena(height); }),
        targets.end());

    // Pattern duration is the final limit for every attack. This is important
    // for homing bullets, which could otherwise remain inside the arena.
    if (activePattern != nullptr && activePattern->isFinished())
    {
        bullets.clear();
        soulProjectiles.clear();
        targets.clear();
        activePattern->reset();
        activePattern.reset();
    }
}

void Arena::reset()
{
    if (activePattern != nullptr)
    {
        activePattern->reset();
        activePattern.reset();
    }
    bullets.clear();
    soulProjectiles.clear();
    targets.clear();
    damageTaken = 0;
    width = defaultWidth;
    height = defaultHeight;
    soul.keepInsideRoom(width, height);
}

bool Arena::isPatternActive() const
{
    return activePattern != nullptr;
}

float Arena::getWarningTimeRemaining() const
{
    return activePattern ? activePattern->getWarningTimeRemaining() : 0.0f;
}

int Arena::getDamageTaken() const
{
    return damageTaken;
}

float Arena::getWidth() const
{
    return width;
}

float Arena::getHeight() const
{
    return height;
}

const Soul& Arena::getSoul() const
{
    return soul;
}

const std::vector<Bullet>& Arena::getBullets() const
{
    return bullets;
}

const std::vector<SoulProjectile>& Arena::getSoulProjectiles() const
{
    return soulProjectiles;
}

const std::vector<Target>& Arena::getTargets() const
{
    return targets;
}
