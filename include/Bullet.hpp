#ifndef BULLET_HPP
#define BULLET_HPP

#include "Entity.hpp"

/**
 * @class Bullet
 * @brief Represents a projectile fired by a tank.
 *
 * This class manages the bullet's movement, lifetime, and collision properties.
 * It also tracks the bullet's owner (Player or Enemy) to prevent friendly fire
 * and assign damage correctly.
 */
class Bullet : public Entity {
public:
    /// @brief Identifies who fired the bullet.
    enum Owner { Player, Enemy };

    Bullet(sf::Vector2f position, sf::Vector2f direction, Owner owner, int damage = 10);

    void update(sf::Time dt) override;
    void draw(sf::RenderTarget& target) const override;

    // Status queries
    bool isAlive() const;
    void kill();
    Owner getOwner() const;
    int getDamage() const;

private:
    float mSpeed;
    sf::Vector2f mDirection;
    bool mIsAlive;
    Owner mOwner;
    int mDamage;
};

#endif // BULLET_HPP