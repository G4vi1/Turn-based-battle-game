#include "BulletHell/SoulProjectile.hpp"
#include "BulletHell/Bullet.hpp"
#include "BulletHell/Target.hpp"

SoulProjectile::SoulProjectile(float x, float y, float speedY)
    : x(x), y(y), speedY(speedY)
{
}

void SoulProjectile::update(float deltaTime) { y += speedY * deltaTime; }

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

bool SoulProjectile::isOutsideArena() const { return y + size < 0.0f; }
void SoulProjectile::deactivate() { active = false; }
bool SoulProjectile::isActive() const { return active; }
float SoulProjectile::getX() const { return x; }
float SoulProjectile::getY() const { return y; }
float SoulProjectile::getSize() const { return size; }
