#include "Sniper.hpp"
#include "Player.hpp"
#include <cmath>

Sniper::Sniper()
: mState(State::Idle)
, mStateTimer(sf::seconds(3.f)) // Start with a 3-second idle time
, mAimingLine(sf::Lines, 2)
{
    auto shape = std::make_unique<sf::RectangleShape>(sf::Vector2f(25.f, 60.f)); // Long rectangle
    shape->setOrigin(12.5f, 30.f);
    shape->setFillColor(sf::Color::Cyan);
    mShape = std::move(shape);

    mSpeed = 0.f; // Stationary
    mHealth = 120;
    // Fire rate is controlled by the state machine, not a simple cooldown
    mFireRate = sf::seconds(0);
}

void Sniper::update(sf::Time dt) {
    mStateTimer -= dt;

    switch (mState) {
        case State::Idle:
            if (mStateTimer <= sf::Time::Zero) {
                mState = State::Aiming;
                mStateTimer = sf::seconds(2.f); // 2 seconds to aim
            }
            break;

        case State::Aiming:
            if (mPlayerTarget) {
                // Update aiming line
                sf::Vector2f myPos = getPosition();
                sf::Vector2f playerPos = mPlayerTarget->getPosition();
                mAimingLine[0].position = myPos;
                mAimingLine[0].color = sf::Color::Red;
                mAimingLine[1].position = playerPos;
                mAimingLine[1].color = sf::Color::Red;

                // Update facing direction
                sf::Vector2f direction = playerPos - myPos;
                float angle = atan2(direction.y, direction.x) * 180 / M_PI + 90;
                mShape->setRotation(angle);
                mFacingDirection = direction;
            }
            if (mStateTimer <= sf::Time::Zero) {
                mState = State::Firing;
            }
            break;

        case State::Firing:
            mIsShooting = true;
            mState = State::Idle;
            mStateTimer = sf::seconds(5.f); // 5-second cooldown after firing
            break;
    }

    // No need to call Tank::update(dt) as it is stationary
}

void Sniper::draw(sf::RenderTarget& target) const {
    Tank::draw(target); // Draw the tank itself
    if (mState == State::Aiming) {
        target.draw(mAimingLine);
    }
}