#ifndef HEAVY_HPP
#define HEAVY_HPP

#include "Enemy.hpp"

class Heavy : public Enemy {
public:
    Heavy();
    void update(sf::Time dt) override;

private:
    sf::Time mDirectionChangeCooldown;
};

#endif // HEAVY_HPP