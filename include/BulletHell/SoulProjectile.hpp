#ifndef BULLET_HELL_SOUL_PROJECTILE_HPP
#define BULLET_HELL_SOUL_PROJECTILE_HPP

class Bullet;
class Target;

class SoulProjectile
{
public:
    SoulProjectile(float x, float y, float speedX, float speedY,
                   float arenaWidth, float arenaHeight);
    void update(float deltaTime);
    bool collidesWith(const Bullet& bullet) const;
    bool collidesWith(const Target& target) const;
    bool isOutsideArena() const;
    void deactivate();
    bool isActive() const;
    float getX() const;
    float getY() const;
    float getSize() const;

private:
    float x;
    float y;
    float speedX;
    float speedY;
    float arenaWidth;
    float arenaHeight;
    float size = 6.0f;
    bool active = true;
};

#endif
