#ifndef TANK_HPP
#define TANK_HPP

#include "Entity.hpp"

/**
 * @class Tank
 * @brief A base class for all tank-like objects in the game.
 *
 * This class inherits from Entity and adds properties common to all tanks,
 * such as health, speed, and combat-related methods like damage() and heal().
 * It serves as the parent for both the Player and Enemy classes.
 */
class Tank : public Entity {
public:
    Tank();

    virtual void update(sf::Time dt) override;
    virtual void draw(sf::RenderTarget& target) const override;

    // Movement and orientation
    void setVelocity(sf::Vector2f velocity);
    void setVelocity(float vx, float vy);
    sf::Vector2f getFacingDirection() const;

    // Combat
    void damage(int amount);
    void heal(int amount);
    void setInvincible(sf::Time duration);

    // Status queries
    bool isAlive() const;
    int getHealth() const;
    bool isInvincible() const;

protected:
    float mSpeed;
    int mHealth;
    sf::Vector2f mFacingDirection;

    // Invincibility state
    bool mIsInvincible;
    sf::Time mInvincibilityTimer;
    sf::Time mFlickerTimer;
};

#endif // TANK_HPP