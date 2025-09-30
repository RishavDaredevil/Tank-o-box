#ifndef POWERUP_HPP
#define POWERUP_HPP

#include "Entity.hpp"

/**
 * @class PowerUp
 * @brief Represents a collectible item that provides a temporary benefit.
 *
 * Power-ups are entities that can be collected by the player. They have a limited
 * lifetime and are destroyed either upon collection or when their time expires.
 */
class PowerUp : public Entity
{
public:
    /// @brief Defines the different types of power-ups available.
    enum Type { HealthPack, SpreadShot, Shield };

    PowerUp(Type type, sf::Vector2f position);

    void update(sf::Time dt) override;
    void draw(sf::RenderTarget& target) const override;

    Type getType() const;
    bool isAlive() const;
    void kill();

private:
    Type mType;
    bool mIsAlive;
    sf::Time mLifetime;
};

#endif // POWERUP_HPP