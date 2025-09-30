#include "Player.hpp"
#include <SFML/Graphics.hpp>
#include <cmath>

Player::Player(PlayerID id)
: mPlayerID(id)
, mSpreadShotActive(false)
, mSpreadShotTimer(sf::Time::Zero)
{
    auto shape = std::make_unique<sf::RectangleShape>(sf::Vector2f(40.f, 40.f));
    shape->setOrigin(20.f, 20.f);

    if (mPlayerID == ONE) {
        shape->setFillColor(sf::Color::Green);
    } else {
        shape->setFillColor(sf::Color::Blue);
    }

    mShape = std::move(shape);
    mSpeed = 200.f;
}

void Player::handleInput() {
    float vx = 0.f;
    float vy = 0.f;

    if (mPlayerID == ONE) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) vy -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) vy += 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) vx -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) vx += 1.f;
    } else { // Player TWO
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))    vy -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))  vy += 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))  vx -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) vx += 1.f;
    }

    sf::Vector2f direction(vx, vy);
    if (vx != 0 && vy != 0) {
        float length = std::sqrt(vx * vx + vy * vy);
        direction /= length;
    }

    setVelocity(direction * mSpeed);
}

void Player::update(sf::Time dt) {
    Tank::update(dt);

    if (mSpreadShotActive) {
        mSpreadShotTimer -= dt;
        if (mSpreadShotTimer <= sf::Time::Zero) {
            mSpreadShotActive = false;
        }
    }
}

void Player::activateShield() {
    setInvincible(sf::seconds(10.f));
}

void Player::activateSpreadShot() {
    mSpreadShotActive = true;
    mSpreadShotTimer = sf::seconds(10.f);
}

bool Player::isSpreadShotActive() const {
    return mSpreadShotActive;
}