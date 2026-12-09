// Declares the controlled interface used by patterns to create projectiles.
#ifndef BULLET_HELL_BULLET_EMITTER_HPP
#define BULLET_HELL_BULLET_EMITTER_HPP

#include "BulletHell/Bullet.hpp"
#include <vector>

class BulletEmitter
{
public:
    explicit BulletEmitter(std::vector<Bullet>& bullets);

    void spawn(float x,
               float y,
               float speedX,
               float speedY,
               float size,
               int damage,
               float height = -1.0f,
               bool homing = false);

private:
    std::vector<Bullet>& bullets;
};

#endif
