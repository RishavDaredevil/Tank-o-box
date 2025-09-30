#include "Tank.hpp"
#include <cmath>

Tank::Tank()
: mSpeed(100.f)
, mHealth(100)
, mFacingDirection(0.f, -1.f) // Start facing up
, mIsInvincible(false)
, mInvincibilityTimer(sf::Time::Zero)
, mFlickerTimer(sf::Time::Zero)
{
}

void Tank::setVelocity(sf::Vector2f velocity)
{
    mVelocity = velocity;
}

void Tank::setVelocity(float vx, float vy)
{
    mVelocity.x = vx;
    mVelocity.y = vy;
}

void Tank::update(sf::Time dt)
{
    if (mIsInvincible) {
        mInvincibilityTimer -= dt;
        mFlickerTimer -= dt;

        if (mFlickerTimer <= sf::Time::Zero) {
            mFlickerTimer = sf::seconds(0.1f); // Flicker every 0.1s
        }
        if (mInvincibilityTimer <= sf::Time::Zero) {
            mIsInvincible = false;
        }
    }

    if (mVelocity.x != 0 || mVelocity.y != 0) {
        mFacingDirection = mVelocity;
    }
    mShape->move(mVelocity * dt.asSeconds());
}

void Tank::draw(sf::RenderTarget& target) const
{
    if (mIsInvincible) {
        // Draw only for half of the flicker cycle
        if (mFlickerTimer > sf::seconds(0.05f)) {
            target.draw(*mShape);
        }
    } else {
        target.draw(*mShape);
    }
}

sf::Vector2f Tank::getFacingDirection() const
{
    if (mFacingDirection.x == 0.f && mFacingDirection.y == 0.f) {
        return sf::Vector2f(0.f, -1.f); // Default up
    }
    float length = std::sqrt(mFacingDirection.x * mFacingDirection.x + mFacingDirection.y * mFacingDirection.y);
    return mFacingDirection / length;
}

void Tank::damage(int amount) {
    if (!mIsInvincible) {
        mHealth -= amount;
        if (mHealth < 0) {
            mHealth = 0;
        }
        mIsInvincible = true;
        mInvincibilityTimer = sf::seconds(1.5f); // 1.5 seconds of invincibility
        mFlickerTimer = sf::seconds(0.1f);
    }
}

void Tank::heal(int amount) {
    mHealth += amount;
    if (mHealth > 100) { // Assume 100 is max health for simplicity
        mHealth = 100;
    }
}

bool Tank::isAlive() const {
    return mHealth > 0;
}

int Tank::getHealth() const {
    return mHealth;
}

bool Tank::isInvincible() const {
    return mIsInvincible;
}

void Tank::setInvincible(sf::Time duration) {
    mIsInvincible = true;
    mInvincibilityTimer = duration;
    mFlickerTimer = sf::seconds(0.1f); // Reset flicker timer as well
}