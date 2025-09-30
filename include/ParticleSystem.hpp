#ifndef PARTICLE_SYSTEM_HPP
#define PARTICLE_SYSTEM_HPP

#include "Particle.hpp"
#include <SFML/Graphics.hpp>
#include <vector>

/**
 * @class ParticleSystem
 * @brief A simple particle system for creating effects like explosions.
 *
 * This class manages a pool of particles and renders them efficiently using
 * a sf::VertexArray. It is used to create the explosion effect when a tank
 * is destroyed.
 */
class ParticleSystem : public sf::Drawable, public sf::Transformable
{
public:
    ParticleSystem(unsigned int count);

    /// @brief Updates the lifetime and position of all active particles.
    void update(sf::Time dt);

    /// @brief Emits a burst of particles from a specified position and color.
    void emit(sf::Vector2f position, sf::Color color);

private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;

    std::vector<Particle> m_particles;
    sf::VertexArray m_vertices;
    sf::Time m_lifetime;
    unsigned int m_particleIndex;
};

#endif // PARTICLE_SYSTEM_HPP