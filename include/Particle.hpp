#ifndef PARTICLE_HPP
#define PARTICLE_HPP

#include <SFML/System/Vector2.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Graphics/Color.hpp>

struct Particle
{
    sf::Vector2f velocity;
    sf::Time lifetime;
    sf::Color color;
};

#endif // PARTICLE_HPP