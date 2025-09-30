#include "Enemy.hpp"
#include "Player.hpp"

Enemy::Enemy()
: mPlayerTarget(nullptr)
, mIsShooting(false)
, mFireCooldown(sf::Time::Zero)
, mFireRate(sf::seconds(2.f)) // A default fire rate, can be overridden
{
    // Default constructor for the base Enemy class
}

void Enemy::setPlayerTarget(const Player* player)
{
    mPlayerTarget = player;
}

bool Enemy::wantsToShoot() const
{
    return mIsShooting;
}

void Enemy::resetShot()
{
    mIsShooting = false;
}