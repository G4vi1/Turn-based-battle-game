// Owns the active attack, Soul, projectiles, collisions, and phase result.
#ifndef BULLET_HELL_ARENA_HPP
#define BULLET_HELL_ARENA_HPP

#include "BulletHell/AttackPattern.hpp"
#include "BulletHell/Bullet.hpp"
#include "BulletHell/Soul.hpp"
#include <memory>
#include <random>
#include <vector>

class Arena
{
    public:
        Arena(float width, float height);
        void placeSoul(float startX, float startY, float speed);
        void moveSoulUp(float deltaTime);
        void moveSoulDown(float deltaTime);
        void moveSoulLeft(float deltaTime);
        void moveSoulRight(float deltaTime);

        // Begins an attack pattern and owns it until the phase finishes.
        void startPattern(std::unique_ptr<AttackPattern> pattern);

        // Updates the current pattern and every active bullet.
        void update(float deltaTime);

        // Clears the current phase and its accumulated result.
        void reset();

        // Reports whether a pattern or its remaining bullets are still active.
        bool isPatternActive() const;
        float getWarningTimeRemaining() const;

        // Returns the total damage accumulated during the current pattern.
        int getDamageTaken() const;

        float getWidth() const;
        float getHeight() const;
        const Soul& getSoul() const;
        const std::vector<Bullet>& getBullets() const;

    private:
        float width; // The width of the arena
        float height; // The height of the arena
        float defaultWidth;
        float defaultHeight;
        Soul soul; // The Soul object representing the player
        std::unique_ptr<AttackPattern> activePattern;
        std::vector<Bullet> bullets;
        int damageTaken;
        float hitInvincibilityDuration;
        std::mt19937 random;

};

#endif
