#include "Scout.hpp"
#include <cstdlib>

Scout::Scout() {
    auto shape = std::make_unique<sf::RectangleShape>(sf::Vector2f(35.f, 50.f)); // A rectangle
    shape->setOrigin(17.5f, 25.f);
    shape->setFillColor(sf::Color(128, 0, 128)); // Purple
    mShape = std::move(shape);

    mSpeed = 250.f; // Faster than the player
    mHealth = 50;   // Low HP
    mDirectionChangeCooldown = sf::seconds(1.f);
    mFireRate = sf::seconds(1.5f); // Fires more often
    mFireCooldown = mFireRate;
}

void Scout::update(sf::Time dt) {
    // Cooldown for changing direction
    mDirectionChangeCooldown -= dt;
    if (mDirectionChangeCooldown <= sf::Time::Zero) {
        int randomDirection = rand() % 4; // Moves cardinally
        float vx = 0, vy = 0;
        switch (randomDirection) {
            case 0: vy = -1; break; // N
            case 1: vx = 1; break;  // E
            case 2: vy = 1; break;  // S
            case 3: vx = -1; break; // W
        }
        setVelocity(vx * mSpeed, vy * mSpeed);
        mDirectionChangeCooldown = sf::seconds(1.f + (rand() % 2)); // Change direction every 1-2 seconds
    }

    // Cooldown for firing
    mFireCooldown -= dt;
    if (mFireCooldown <= sf::Time::Zero) {
        mIsShooting = true;
        mFireCooldown = mFireRate;
    }

    Tank::update(dt);
}