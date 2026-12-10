#include "BulletHell/Target.hpp"

Target::Target(float x, float y, float speedY, float size, int damage)
    : x(x), y(y), speedY(speedY), size(size), damage(damage)
{
}

void Target::update(float deltaTime) { y += speedY * deltaTime; }

bool Target::collidesWith(const Soul& soul) const
{
    return active && x < soul.getX() + soul.getSize() && x + size > soul.getX() &&
           y < soul.getY() + soul.getSize() && y + size > soul.getY();
}

void Target::deactivate() { active = false; }
bool Target::isActive() const { return active; }
bool Target::isOutsideArena(float arenaHeight) const { return y > arenaHeight; }
float Target::getX() const { return x; }
float Target::getY() const { return y; }
float Target::getSize() const { return size; }
int Target::getDamage() const { return damage; }
