#ifndef LEVEL_HPP
#define LEVEL_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Entity.hpp"

/// @brief Holds data for spawning an enemy.
struct SpawnPoint {
    char type;
    sf::Vector2f position;
};

/**
 * @class Level
 * @brief Manages the game's level, including walls and spawn points.
 *
 * This class is responsible for parsing a 2D layout (a vector of strings)
 * to create the level's geometry (walls) and to identify the starting
 * positions for players and enemies.
 */
class Level {
public:
    Level();

    /// @brief Loads a specific level layout by its number.
    void load(int levelNumber);
    void draw(sf::RenderTarget& target) const;

    // Getters for level data
    const std::vector<sf::RectangleShape>& getWalls() const;
    const std::vector<SpawnPoint>& getSpawnPoints() const;
    sf::Vector2f getPlayer1SpawnPoint() const;
    sf::Vector2f getPlayer2SpawnPoint() const;

private:
    /// @brief Parses the layout data to build the walls and find spawn points.
    void setupLevel(const std::vector<std::string>& layout);

    std::vector<sf::RectangleShape> mWalls;
    std::vector<SpawnPoint> mSpawnPoints;
    sf::Vector2f mPlayer1SpawnPoint;
    sf::Vector2f mPlayer2SpawnPoint;
    sf::Vector2f mTileSize;
};

#endif // LEVEL_HPP