#ifndef BULLET_HELL_TARGET_HPP
#define BULLET_HELL_TARGET_HPP

#include "BulletHell/Soul.hpp"

class Target
{
public:
    Target(float x, float y, float speedY, float size, int damage);
    void update(float deltaTime);
    bool collidesWith(const Soul& soul) const;
    void deactivate();
    bool isActive() const;
    bool isOutsideArena(float arenaHeight) const;
    float getX() const;
    float getY() const;
    float getSize() const;
    int getDamage() const;

private:
    float x;
    float y;
    float speedY;
    float size;
    int damage;
    bool active = true;
};

#endif
