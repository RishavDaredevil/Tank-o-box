#ifndef GRUNT_HPP
#define GRUNT_HPP

#include "Enemy.hpp"

class Grunt : public Enemy {
public:
    Grunt();
    void update(sf::Time dt) override;

private:
    sf::Time mDirectionChangeCooldown;
};

#endif // GRUNT_HPP