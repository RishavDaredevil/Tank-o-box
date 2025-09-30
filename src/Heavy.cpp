#include "Heavy.hpp"
#include <cstdlib>

Heavy::Heavy() {
    auto shape = std::make_unique<sf::RectangleShape>(sf::Vector2f(60.f, 60.f)); // Large square
    shape->setOrigin(30.f, 30.f);
    shape->setFillColor(sf::Color(80, 80, 80)); // Dark Gray
    mShape = std::move(shape);

    mSpeed = 50.f;  // Very slow
    mHealth = 300;  // Very high HP
    mDirectionChangeCooldown = sf::seconds(4.f);
    mFireRate = sf::seconds(5.f); // Fires very slowly
    mFireCooldown = mFireRate;
}

void Heavy::update(sf::Time dt) {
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
        mDirectionChangeCooldown = sf::seconds(3.f + (rand() % 4)); // Change direction every 3-6 seconds
    }

    // Cooldown for firing
    mFireCooldown -= dt;
    if (mFireCooldown <= sf::Time::Zero) {
        mIsShooting = true;
        mFireCooldown = mFireRate;
    }

    Tank::update(dt);
}