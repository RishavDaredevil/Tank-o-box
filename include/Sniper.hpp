#ifndef SNIPER_HPP
#define SNIPER_HPP

#include "Enemy.hpp"
#include <SFML/Graphics/VertexArray.hpp>

class Sniper : public Enemy {
public:
    Sniper();
    void update(sf::Time dt) override;
    void draw(sf::RenderTarget& target) const override;

private:
    enum class State { Idle, Aiming, Firing };
    State mState;
    sf::Time mStateTimer;
    sf::VertexArray mAimingLine;
};

#endif // SNIPER_HPP