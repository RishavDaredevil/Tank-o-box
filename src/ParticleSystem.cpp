#include "ParticleSystem.hpp"
#include <cstdlib>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

ParticleSystem::ParticleSystem(unsigned int count)
: m_particles(count)
, m_vertices(sf::Points, count)
, m_lifetime(sf::seconds(1.f))
, m_particleIndex(0)
{
}

void ParticleSystem::update(sf::Time dt)
{
    for (std::size_t i = 0; i < m_particles.size(); ++i)
    {
        Particle& p = m_particles[i];
        if (p.lifetime > sf::Time::Zero)
        {
            p.lifetime -= dt;

            m_vertices[i].position += p.velocity * dt.asSeconds();

            float ratio = p.lifetime.asSeconds() / m_lifetime.asSeconds();
            m_vertices[i].color.a = static_cast<sf::Uint8>(ratio * 255);
        }
    }
}

void ParticleSystem::emit(sf::Vector2f position, sf::Color color)
{
    for (int i = 0; i < 30; ++i) // Emit 30 particles for an explosion
    {
        float angle = (rand() % 360) * M_PI / 180.f;
        float speed = (rand() % 150) + 50.f;
        m_particles[m_particleIndex].velocity = sf::Vector2f(std::cos(angle) * speed, std::sin(angle) * speed);
        m_particles[m_particleIndex].lifetime = sf::seconds((rand() % 50) / 100.f + 0.5f); // 0.5 to 1.0 seconds lifetime
        m_particles[m_particleIndex].color = color;

        m_vertices[m_particleIndex].position = position;
        m_vertices[m_particleIndex].color = color;

        m_particleIndex = (m_particleIndex + 1) % m_particles.size();
    }
}

void ParticleSystem::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    states.transform *= getTransform();
    states.texture = NULL;
    target.draw(m_vertices, states);
}