#ifndef RUSHER_HPP
#define RUSHER_HPP

#include "Enemy.hpp"

class Rusher : public Enemy {
public:
    Rusher();
    void update(sf::Time dt) override;
};

#endif // RUSHER_HPP