#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "Tank.hpp"

/**
 * @class Player
 * @brief Represents a player-controlled tank.
 *
 * This class extends the base Tank class with functionality specific to players,
 * such as handling keyboard input for movement and managing power-up states.
 * It can be instantiated as Player ONE or Player TWO with different control schemes.
 */
class Player : public Tank {
public:
    enum PlayerID { ONE, TWO };

    Player(PlayerID id = ONE);

    /// @brief Reads keyboard input to set the player's velocity.
    void handleInput();

    /// @brief Updates the player's state, including power-up timers.
    void update(sf::Time dt) override;

    // Power-up activation methods
    void activateShield();
    void activateSpreadShot();
    bool isSpreadShotActive() const;

private:
    PlayerID mPlayerID;
    bool mSpreadShotActive;
    sf::Time mSpreadShotTimer;
};

#endif // PLAYER_HPP