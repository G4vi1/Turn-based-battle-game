#include "BulletHell/SoulProjectile.hpp"
#include "BulletHell/Bullet.hpp"
#include "BulletHell/Target.hpp"

SoulProjectile::SoulProjectile(float x, float y, float speedX, float speedY,
                               float arenaWidth, float arenaHeight)
    : x(x), y(y), speedX(speedX), speedY(speedY),
      arenaWidth(arenaWidth), arenaHeight(arenaHeight)
{
}

void SoulProjectile::update(float deltaTime)
{
    x += speedX * deltaTime;
    y += speedY * deltaTime;
}

bool SoulProjectile::collidesWith(const Bullet& bullet) const
{
    return active && bullet.isActive() &&
           x < bullet.getX() + bullet.getSize() && x + size > bullet.getX() &&
           y < bullet.getY() + bullet.getHeight() && y + size > bullet.getY();
}

bool SoulProjectile::collidesWith(const Target& target) const
{
    return active && target.isActive() &&
           x < target.getX() + target.getSize() && x + size > target.getX() &&
           y < target.getY() + target.getSize() && y + size > target.getY();
}

bool SoulProjectile::isOutsideArena() const
{
    return x + size < 0.0f || x > arenaWidth ||
           y + size < 0.0f || y > arenaHeight;
}
void SoulProjectile::deactivate() { active = false; }
bool SoulProjectile::isActive() const { return active; }
float SoulProjectile::getX() const { return x; }
float SoulProjectile::getY() const { return y; }
float SoulProjectile::getSize() const { return size; }
