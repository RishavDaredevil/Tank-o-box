#include "PowerUp.hpp"

PowerUp::PowerUp(Type type, sf::Vector2f position)
: mType(type)
, mIsAlive(true)
, mLifetime(sf::seconds(10.f)) // Power-ups last for 10 seconds
{
    // Common properties for all power-up shapes
    auto rectShape = std::make_unique<sf::RectangleShape>(sf::Vector2f(30.f, 30.f));
    rectShape->setOrigin(15.f, 15.f);
    rectShape->setPosition(position);

    switch (mType)
    {
        case HealthPack:
        {
            // A white cross on a red background. For simplicity, we'll make a red square.
            // The cross can be drawn separately if needed, but this is faster.
            rectShape->setFillColor(sf::Color::Red);
            // In a real game, we'd add a white cross shape on top.
            // For this project, a simple red box is sufficient to identify it.
            break;
        }
        case SpreadShot:
        {
            // Green icon with three dots (represented by a green square)
            rectShape->setFillColor(sf::Color::Green);
            break;
        }
        case Shield:
        {
            // Blue circle icon (represented by a blue square for consistency)
            rectShape->setFillColor(sf::Color::Blue);
            break;
        }
    }
    mShape = std::move(rectShape);
}

void PowerUp::update(sf::Time dt)
{
    mLifetime -= dt;
    if (mLifetime <= sf::Time::Zero)
    {
        mIsAlive = false;
    }
}

void PowerUp::draw(sf::RenderTarget& target) const
{
    if (mIsAlive)
    {
        target.draw(*mShape);
    }
}

PowerUp::Type PowerUp::getType() const
{
    return mType;
}

bool PowerUp::isAlive() const
{
    return mIsAlive;
}

void PowerUp::kill()
{
    mIsAlive = false;
}