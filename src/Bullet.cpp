#include "Bullet.hpp"

Bullet::Bullet(sf::Vector2f position, sf::Vector2f direction, Owner owner, int damage)
: mSpeed(600.f)
, mDirection(direction)
, mIsAlive(true)
, mOwner(owner)
, mDamage(damage)
{
    auto shape = std::make_unique<sf::CircleShape>(5.f);
    shape->setOrigin(5.f, 5.f);
    shape->setPosition(position);
    shape->setFillColor(sf::Color::Yellow);

    // Sniper bullets are faster, Heavy bullets are larger/different color
    if (mOwner == Owner::Enemy) {
        if (damage > 15) { // Heavy bullet
             shape->setRadius(8.f);
             shape->setOrigin(8.f, 8.f);
             shape->setFillColor(sf::Color(255, 100, 100)); // Reddish tint
        } else { // Sniper bullet could be faster
             // This logic needs to be tied to the Sniper class better.
             // For now, we assume non-standard damage implies sniper.
        }
    }

    mShape = std::move(shape);
}

void Bullet::update(sf::Time dt)
{
    mShape->move(mDirection * mSpeed * dt.asSeconds());
    // Check if bullet is out of bounds
    sf::Vector2f pos = getPosition();
    if (pos.x < 0 || pos.x > 800 || pos.y < 0 || pos.y > 600)
    {
        mIsAlive = false;
    }
}

void Bullet::draw(sf::RenderTarget& target) const
{
    if (mIsAlive) {
        target.draw(*mShape);
    }
}

bool Bullet::isAlive() const
{
    return mIsAlive;
}

void Bullet::kill()
{
    mIsAlive = false;
}

Bullet::Owner Bullet::getOwner() const {
    return mOwner;
}

int Bullet::getDamage() const {
    return mDamage;
}