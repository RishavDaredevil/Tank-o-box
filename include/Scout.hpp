#ifndef SCOUT_HPP
#define SCOUT_HPP

#include "Enemy.hpp"

class Scout : public Enemy {
public:
    Scout();
    void update(sf::Time dt) override;

private:
    sf::Time mDirectionChangeCooldown;
};

#endif // SCOUT_HPP