// Adds pattern-requested projectiles to the Arena-owned collection.
#include "BulletHell/BulletEmitter.hpp"

BulletEmitter::BulletEmitter(std::vector<Bullet>& bullets)
    : bullets(bullets)
{
}

void BulletEmitter::spawn(float x,
                          float y,
                          float speedX,
                          float speedY,
                          float size,
                          int damage,
                          float height,
                          bool homing)
{
    bullets.emplace_back(
        x, y, speedX, speedY, size, damage, height, homing);
}
