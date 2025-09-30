#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Player.hpp"
#include "Level.hpp"
#include "Bullet.hpp"
#include "Enemy.hpp"
#include "Grunt.hpp"
#include "Scout.hpp"
#include "Rusher.hpp"
#include "Sniper.hpp"
#include "Heavy.hpp"
#include "ParticleSystem.hpp"
#include "PowerUp.hpp"
#include "HighScoreManager.hpp"

/**
 * @class Game
 * @brief The main class that orchestrates the entire game.
 *
 * This class is responsible for the main game loop, managing game states (e.g., MainMenu, Playing),
 * handling window events, and owning all game objects like players, enemies, and the level.
 */
class Game {
public:
    /// @brief Defines the different states the game can be in.
    enum class GameState { MainMenu, Playing, Paused, GameOver, HighScores, EnterName, Multiplayer, MPGameOver };

    Game();

    /// @brief Starts and runs the main game loop.
    void run();

private:
    // Core Game Loop Methods
    void processEvents();
    void update(sf::Time deltaTime);
    void render();

    // Game Logic and State Management
    void checkCollisions(sf::Vector2f oldPlayer1Pos, sf::Vector2f oldPlayer2Pos, const std::vector<sf::Vector2f>& oldEnemyPos);
    void spawnEnemies();
    void resetGame(bool resetScores = true);
    void resetRound();

    // Asset and UI Management
    void loadAssets();
    void renderUI();

    GameState mGameState;
    sf::RenderWindow mWindow;

    // Game Objects
    Player mPlayer1;
    Player mPlayer2;
    Level mLevel;
    std::vector<std::unique_ptr<Bullet>> mBullets;
    std::vector<std::unique_ptr<Enemy>> mEnemies;
    std::vector<std::unique_ptr<PowerUp>> mPowerUps;
    ParticleSystem mExplosions;

    // Player State
    sf::Time mPlayer1FireCooldown;
    sf::Time mPlayer2FireCooldown;
    const sf::Time PlayerFireRate = sf::seconds(0.5f);
    int mScore; // For single player
    int mPlayer1Score;
    int mPlayer2Score;

    // UI Resources
    sf::Font mFont;

    // In-Game HUD
    sf::Text mScoreText; // For single player
    sf::Text mLevelText;
    sf::RectangleShape mHealthBarBack; // For single player
    sf::RectangleShape mHealthBarFront;
    sf::Text mPlayer1ScoreText;
    sf::Text mPlayer2ScoreText;

    // Main Menu
    sf::Text mMenuTitle;
    sf::Text mMenuPlay;
    sf::Text mMenuMultiplayer;
    sf::Text mMenuHighScores;
    sf::Text mMenuQuit;

    // Game Over
    sf::Text mGameOverText;
    sf::Text mPausedText;
    sf::Text mMPGameOverText;

    // High Scores
    HighScoreManager mHighScoreManager;
    std::vector<sf::Text> mHighScoreTexts;
    sf::Text mHighScoresTitle;

    // Name Entry
    sf::Text mEnterNamePrompt;
    std::string mPlayerName;
    sf::Text mPlayerNameText;
};

#endif // GAME_HPP