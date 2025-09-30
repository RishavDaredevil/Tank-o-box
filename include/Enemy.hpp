#ifndef ENEMY_HPP
#define ENEMY_HPP

#include "Tank.hpp"
#include <memory>

class Player; // Forward declaration

/**
 * @class Enemy
 * @brief An abstract base class for all AI-controlled tanks.
 *
 * This class extends Tank and provides a basic framework for enemy AI.
 * It holds a reference to the player for targeting purposes and manages
 * shooting behavior. Each specific enemy type must implement its own update method.
 */
class Enemy : public Tank {
public:
    Enemy();
    virtual ~Enemy() = default;

    /// @brief Sets the player as the target for the enemy's AI.
    void setPlayerTarget(const Player* player);

    /// @brief Pure virtual update method, forcing derived classes to implement their AI.
    virtual void update(sf::Time dt) override = 0;

    /// @brief Checks if the enemy wants to fire a projectile in the current frame.
    bool wantsToShoot() const;

    /// @brief Resets the shooting flag after a bullet has been fired by the Game class.
    void resetShot();

protected:
    const Player* mPlayerTarget;
    bool mIsShooting;
    sf::Time mFireCooldown;
    sf::Time mFireRate;
};

#endif // ENEMY_HPP