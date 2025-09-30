#include "Grunt.hpp"
#include <cstdlib> // For rand()
#include <ctime>   // For time()

Grunt::Grunt() {
    // Seed random number generator once
    static bool seeded = false;
    if (!seeded) {
        srand(time(NULL));
        seeded = true;
    }

    auto shape = std::make_unique<sf::RectangleShape>(sf::Vector2f(40.f, 40.f));
    shape->setOrigin(20.f, 20.f);
    shape->setFillColor(sf::Color(139, 0, 0)); // Dark Red
    mShape = std::move(shape);

    mSpeed = 75.f; // Slower than the player
    mDirectionChangeCooldown = sf::seconds(2.f);
    mFireRate = sf::seconds(3.f); // Fires every 3 seconds
    mFireCooldown = mFireRate;
}

void Grunt::update(sf::Time dt) {
    // Cooldown for changing direction
    mDirectionChangeCooldown -= dt;
    if (mDirectionChangeCooldown <= sf::Time::Zero) {
        int randomDirection = rand() % 8; // 8 directions (N, NE, E, SE, S, SW, W, NW)
        float vx = 0, vy = 0;
        switch (randomDirection) {
            case 0: vy = -1; break; // N
            case 1: vy = -1; vx = 1; break;  // NE
            case 2: vx = 1; break;   // E
            case 3: vy = 1; vx = 1; break;   // SE
            case 4: vy = 1; break;   // S
            case 5: vy = 1; vx = -1; break;  // SW
            case 6: vx = -1; break;  // W
            case 7: vy = -1; vx = -1; break; // NW
        }
        setVelocity(vx * mSpeed, vy * mSpeed);
        mDirectionChangeCooldown = sf::seconds(2.f + (rand() % 3)); // Change direction every 2-4 seconds
    }

    // Cooldown for firing
    mFireCooldown -= dt;
    if (mFireCooldown <= sf::Time::Zero) {
        mIsShooting = true;
        mFireCooldown = mFireRate;
    }

    Tank::update(dt);
}