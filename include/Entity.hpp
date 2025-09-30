#ifndef ENTITY_HPP
#define ENTITY_HPP

#include <SFML/Graphics.hpp>
#include <memory>

/**
 * @class Entity
 * @brief An abstract base class for all game objects.
 *
 * This class provides the basic interface and common properties for any object
 * that exists within the game world, such as tanks, bullets, and power-ups.
 * It handles position, velocity, and the visual representation (shape).
 */
class Entity {
public:
    virtual ~Entity() = default;

    // Pure virtual functions that must be implemented by derived classes.
    virtual void update(sf::Time dt) = 0;
    virtual void draw(sf::RenderTarget& target) const = 0;

    // Common getters and setters for all entities.
    sf::Vector2f getPosition() const { return mShape->getPosition(); }
    sf::FloatRect getGlobalBounds() const { return mShape->getGlobalBounds(); }
    void setPosition(sf::Vector2f position) { mShape->setPosition(position); }
    const sf::Shape& getShape() const { return *mShape; }

protected:
    // Using a smart pointer for the shape allows for polymorphism of SFML shapes.
    std::unique_ptr<sf::Shape> mShape;
    sf::Vector2f mVelocity;
};

#endif // ENTITY_HPP