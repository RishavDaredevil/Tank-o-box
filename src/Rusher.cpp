#include "Rusher.hpp"
#include "Player.hpp"
#include <cmath>

Rusher::Rusher() {
    // A wedge/triangle shape
    auto shape = std::make_unique<sf::ConvexShape>(3);
    shape->setPoint(0, sf::Vector2f(0, -25));
    shape->setPoint(1, sf::Vector2f(-20, 25));
    shape->setPoint(2, sf::Vector2f(20, 25));
    shape->setOrigin(0, 0); // Origin at the geometric center
    shape->setFillColor(sf::Color(255, 165, 0)); // Orange
    mShape = std::move(shape);

    mSpeed = 180.f; // Fast, but not as fast as the Scout
    mHealth = 75;
    mFireRate = sf::seconds(9999); // Effectively never fires
    mFireCooldown = mFireRate;
}

void Rusher::update(sf::Time dt) {
    if (mPlayerTarget) {
        // Move directly towards the player
        sf::Vector2f playerPos = mPlayerTarget->getPosition();
        sf::Vector2f myPos = getPosition();
        sf::Vector2f direction = playerPos - myPos;

        // Normalize the direction vector
        float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        if (length > 0) {
            direction /= length;
        }

        setVelocity(direction * mSpeed);
    } else {
        // If no player, don't move
        setVelocity(0, 0);
    }

    Tank::update(dt);
}