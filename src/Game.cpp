#include "Game.hpp"
#include <algorithm>
#include <cmath>

Game::Game()
: mGameState(GameState::MainMenu)
, mWindow(sf::VideoMode(800, 600), "Tank-o-box")
, mPlayer1(Player::ONE)
, mPlayer2(Player::TWO)
, mPlayer1FireCooldown(sf::Time::Zero)
, mPlayer2FireCooldown(sf::Time::Zero)
, mExplosions(1000)
, mScore(0)
, mPlayer1Score(0)
, mPlayer2Score(0)
, mHighScoreManager("scores.txt")
, mPlayerName("")
{
    loadAssets();
    resetGame();
}

void Game::run()
{
    sf::Clock clock;
    sf::Time timeSinceLastUpdate = sf::Time::Zero;
    const sf::Time TimePerFrame = sf::seconds(1.f / 60.f);

    while (mWindow.isOpen())
    {
        processEvents();
        timeSinceLastUpdate += clock.restart();
        while (timeSinceLastUpdate > TimePerFrame)
        {
            timeSinceLastUpdate -= TimePerFrame;
            processEvents();
            update(TimePerFrame);
        }
        render();
    }
}

void Game::processEvents()
{
    sf::Event event;
    while (mWindow.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            mWindow.close();

        switch (mGameState)
        {
            case GameState::MainMenu:
                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
                {
                    sf::Vector2f mousePos = mWindow.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
                    if (mMenuPlay.getGlobalBounds().contains(mousePos)) {
                        resetGame(true);
                        mGameState = GameState::Playing;
                    } else if (mMenuMultiplayer.getGlobalBounds().contains(mousePos)) {
                        resetGame(true);
                        mGameState = GameState::Multiplayer;
                    } else if (mMenuHighScores.getGlobalBounds().contains(mousePos)) {
                        mHighScoreManager.loadScores();
                        mGameState = GameState::HighScores;
                    } else if (mMenuQuit.getGlobalBounds().contains(mousePos)) {
                        mWindow.close();
                    }
                }
                break;
            case GameState::Playing:
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                    mGameState = GameState::Paused;
                break;
            case GameState::Paused:
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                    mGameState = GameState::Playing;
                break;
            case GameState::GameOver:
            case GameState::MPGameOver:
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                    resetGame(true);
                    mGameState = GameState::MainMenu;
                }
                break;
            case GameState::HighScores:
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                    mGameState = GameState::MainMenu;
                break;
            case GameState::EnterName:
                if (event.type == sf::Event::TextEntered) {
                    if (event.text.unicode < 128 && event.text.unicode != 8 && mPlayerName.length() < 3) {
                        mPlayerName += static_cast<char>(event.text.unicode);
                    }
                } else if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::BackSpace && !mPlayerName.empty()) {
                    mPlayerName.pop_back();
                } else if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter && !mPlayerName.empty()) {
                    mHighScoreManager.addScore(mPlayerName, mScore);
                    mGameState = GameState::HighScores;
                }
                break;
            case GameState::Multiplayer:
                 if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                    mGameState = GameState::Paused;
                break;
        }
    }

    if (mGameState == GameState::Playing) {
        mPlayer1.handleInput();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && mPlayer1FireCooldown <= sf::Time::Zero) {
             if (mPlayer1.isSpreadShotActive()) {
                sf::Vector2f dir = mPlayer1.getFacingDirection();
                float angle = 15.f * M_PI / 180.f;
                sf::Vector2f rightDir(dir.x * std::cos(angle) - dir.y * std::sin(angle), dir.x * std::sin(angle) + dir.y * std::cos(angle));
                sf::Vector2f leftDir(dir.x * std::cos(angle) + dir.y * std::sin(angle), -dir.x * std::sin(angle) + dir.y * std::cos(angle));
                mBullets.push_back(std::make_unique<Bullet>(mPlayer1.getPosition(), dir, Bullet::Owner::Player));
                mBullets.push_back(std::make_unique<Bullet>(mPlayer1.getPosition(), rightDir, Bullet::Owner::Player));
                mBullets.push_back(std::make_unique<Bullet>(mPlayer1.getPosition(), leftDir, Bullet::Owner::Player));
            } else {
                mBullets.push_back(std::make_unique<Bullet>(mPlayer1.getPosition(), mPlayer1.getFacingDirection(), Bullet::Owner::Player));
            }
            mPlayer1FireCooldown = PlayerFireRate;
        }
    } else if (mGameState == GameState::Multiplayer) {
        mPlayer1.handleInput();
        mPlayer2.handleInput();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && mPlayer1FireCooldown <= sf::Time::Zero) {
            mBullets.push_back(std::make_unique<Bullet>(mPlayer1.getPosition(), mPlayer1.getFacingDirection(), Bullet::Owner::Player));
            mPlayer1FireCooldown = PlayerFireRate;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::RShift) && mPlayer2FireCooldown <= sf::Time::Zero) {
            mBullets.push_back(std::make_unique<Bullet>(mPlayer2.getPosition(), mPlayer2.getFacingDirection(), Bullet::Owner::Enemy)); // Using Enemy as P2
            mPlayer2FireCooldown = PlayerFireRate;
        }
    }
}

void Game::update(sf::Time deltaTime)
{
    if (mGameState == GameState::Playing)
    {
        if (mPlayer1FireCooldown > sf::Time::Zero) mPlayer1FireCooldown -= deltaTime;

        sf::Vector2f oldP1Pos = mPlayer1.getPosition();
        mPlayer1.update(deltaTime);
        mExplosions.update(deltaTime);

        std::vector<sf::Vector2f> oldEnemyPositions;
        oldEnemyPositions.reserve(mEnemies.size());
        for (const auto& enemy : mEnemies) oldEnemyPositions.push_back(enemy->getPosition());

        for (auto& enemy : mEnemies) {
            enemy->update(deltaTime);
            if (enemy->wantsToShoot()) {
                mBullets.push_back(std::make_unique<Bullet>(enemy->getPosition(), enemy->getFacingDirection(), Bullet::Owner::Enemy, (dynamic_cast<Heavy*>(enemy.get()) ? 20 : 10)));
                enemy->resetShot();
            }
        }
        for (auto& bullet : mBullets) bullet->update(deltaTime);
        for (auto& powerUp : mPowerUps) powerUp->update(deltaTime);

        checkCollisions(oldP1Pos, {}, oldEnemyPositions);

        mBullets.erase(std::remove_if(mBullets.begin(), mBullets.end(), [](const auto& b) { return !b->isAlive(); }), mBullets.end());
        mPowerUps.erase(std::remove_if(mPowerUps.begin(), mPowerUps.end(), [](const auto& p) { return !p->isAlive(); }), mPowerUps.end());
        mEnemies.erase(std::remove_if(mEnemies.begin(), mEnemies.end(),
            [this](const auto& enemy) {
                if (!enemy->isAlive()) {
                    mExplosions.emit(enemy->getPosition(), enemy->getShape().getFillColor());
                    mScore += 100;
                    if ((rand() % 100) < 25) mPowerUps.push_back(std::make_unique<PowerUp>(static_cast<PowerUp::Type>(rand() % 3), enemy->getPosition()));
                    return true;
                }
                return false;
        }), mEnemies.end());

        if (!mPlayer1.isAlive()) {
            if (mHighScoreManager.isHighScore(mScore)) {
                mPlayerName = "";
                mGameState = GameState::EnterName;
            } else {
                mGameState = GameState::GameOver;
            }
        }
    }
    else if (mGameState == GameState::Multiplayer) {
        if (mPlayer1FireCooldown > sf::Time::Zero) mPlayer1FireCooldown -= deltaTime;
        if (mPlayer2FireCooldown > sf::Time::Zero) mPlayer2FireCooldown -= deltaTime;

        sf::Vector2f oldP1Pos = mPlayer1.getPosition();
        sf::Vector2f oldP2Pos = mPlayer2.getPosition();
        mPlayer1.update(deltaTime);
        mPlayer2.update(deltaTime);
        mExplosions.update(deltaTime);

        for (auto& bullet : mBullets) bullet->update(deltaTime);
        checkCollisions(oldP1Pos, oldP2Pos, {});
        mBullets.erase(std::remove_if(mBullets.begin(), mBullets.end(), [](const auto& b) { return !b->isAlive(); }), mBullets.end());

        if (!mPlayer1.isAlive()) {
            mPlayer2Score++;
            mExplosions.emit(mPlayer1.getPosition(), mPlayer1.getShape().getFillColor());
            if (mPlayer2Score >= 5) mGameState = GameState::MPGameOver;
            else resetRound();
        }
        if (!mPlayer2.isAlive()) {
            mPlayer1Score++;
            mExplosions.emit(mPlayer2.getPosition(), mPlayer2.getShape().getFillColor());
            if (mPlayer1Score >= 5) mGameState = GameState::MPGameOver;
            else resetRound();
        }
    }
}

void Game::render()
{
    mWindow.clear(sf::Color(20, 20, 40));

    switch (mGameState)
    {
        case GameState::MainMenu:
            mWindow.draw(mMenuTitle);
            mWindow.draw(mMenuPlay);
            mWindow.draw(mMenuMultiplayer);
            mWindow.draw(mMenuHighScores);
            mWindow.draw(mMenuQuit);
            break;

        case GameState::Playing:
        case GameState::Paused:
        case GameState::GameOver:
            mLevel.draw(mWindow);
            mPlayer1.draw(mWindow);
            for (const auto& enemy : mEnemies) enemy->draw(mWindow);
            for (const auto& bullet : mBullets) bullet->draw(mWindow);
            for (const auto& powerUp : mPowerUps) powerUp->draw(mWindow);
            mWindow.draw(mExplosions);
            renderUI();

            if (mGameState == GameState::Paused) mWindow.draw(mPausedText);
            else if (mGameState == GameState::GameOver) mWindow.draw(mGameOverText);
            break;

        case GameState::Multiplayer:
            mLevel.draw(mWindow);
            mPlayer1.draw(mWindow);
            mPlayer2.draw(mWindow);
            for (const auto& bullet : mBullets) bullet->draw(mWindow);
            mWindow.draw(mExplosions);

            mPlayer1ScoreText.setString("P1: " + std::to_string(mPlayer1Score));
            mPlayer2ScoreText.setString("P2: " + std::to_string(mPlayer2Score));
            mWindow.draw(mPlayer1ScoreText);
            mWindow.draw(mPlayer2ScoreText);
            break;

        case GameState::MPGameOver:
            mMPGameOverText.setString((mPlayer1Score > mPlayer2Score ? "Player 1 Wins!" : "Player 2 Wins!"));
            mMPGameOverText.setOrigin(mMPGameOverText.getLocalBounds().width / 2, mMPGameOverText.getLocalBounds().height / 2);
            mWindow.draw(mMPGameOverText);
            break;

        case GameState::HighScores:
            mWindow.draw(mHighScoresTitle);
            mHighScoreTexts.clear();
            for (size_t i = 0; i < mHighScoreManager.getScores().size(); ++i) {
                sf::Text text;
                text.setFont(mFont);
                text.setCharacterSize(30);
                const auto& entry = mHighScoreManager.getScores()[i];
                text.setString(std::to_string(i + 1) + ". " + entry.name + " - " + std::to_string(entry.score));
                text.setOrigin(text.getLocalBounds().width / 2, text.getLocalBounds().height / 2);
                text.setPosition(400.f, 150.f + i * 50.f);
                mHighScoreTexts.push_back(text);
                mWindow.draw(mHighScoreTexts.back());
            }
            break;

        case GameState::EnterName:
            mWindow.draw(mEnterNamePrompt);
            mPlayerNameText.setString(mPlayerName);
            mWindow.draw(mPlayerNameText);
            break;
    }

    mWindow.display();
}

void Game::checkCollisions(sf::Vector2f oldP1Pos, sf::Vector2f oldP2Pos, const std::vector<sf::Vector2f>& oldEnemyPos)
{
    // Player-wall
    for (const auto& wall : mLevel.getWalls()) {
        if (mPlayer1.getGlobalBounds().intersects(wall.getGlobalBounds())) mPlayer1.setPosition(oldP1Pos);
        if (mGameState == GameState::Multiplayer && mPlayer2.getGlobalBounds().intersects(wall.getGlobalBounds())) mPlayer2.setPosition(oldP2Pos);
    }
    // Enemy-wall
    for (size_t i = 0; i < mEnemies.size(); ++i) {
        for (const auto& wall : mLevel.getWalls()) {
            if (mEnemies[i]->getGlobalBounds().intersects(wall.getGlobalBounds())) {
                mEnemies[i]->setPosition(oldEnemyPos[i]);
                break;
            }
        }
    }
    // Bullet-wall
    for (auto& bullet : mBullets) {
        for (const auto& wall : mLevel.getWalls()) {
            if (bullet->getGlobalBounds().intersects(wall.getGlobalBounds())) {
                bullet->kill();
                break;
            }
        }
    }
    // Bullet-Tank
    for (auto& bullet : mBullets) {
        if (!bullet->isAlive()) continue;
        if (bullet->getOwner() == Bullet::Owner::Enemy) { // Enemy or P2 bullet
            if (mPlayer1.getGlobalBounds().intersects(bullet->getGlobalBounds())) {
                mPlayer1.damage(bullet->getDamage());
                bullet->kill();
            }
        } else { // Player 1 bullet
            if (mGameState == GameState::Multiplayer) {
                if (mPlayer2.getGlobalBounds().intersects(bullet->getGlobalBounds())) {
                    mPlayer2.damage(bullet->getDamage());
                    bullet->kill();
                }
            } else {
                for (auto& enemy : mEnemies) {
                    if (enemy->getGlobalBounds().intersects(bullet->getGlobalBounds())) {
                        enemy->damage(bullet->getDamage());
                        bullet->kill();
                        break;
                    }
                }
            }
        }
    }
    // Player-PowerUp
    if (mPlayer1.getGlobalBounds().intersects(mLevel.getWalls()[0].getGlobalBounds())) {} // Dummy usage
    for (auto& powerUp : mPowerUps) {
        if (powerUp->isAlive() && mPlayer1.getGlobalBounds().intersects(powerUp->getGlobalBounds())) {
            if(powerUp->getType() == PowerUp::HealthPack) mPlayer1.heal(50);
            else if(powerUp->getType() == PowerUp::SpreadShot) mPlayer1.activateSpreadShot();
            else if(powerUp->getType() == PowerUp::Shield) mPlayer1.activateShield();
            powerUp->kill();
        }
    }
}

void Game::loadAssets()
{
    if (!mFont.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {}
    // HUD
    mScoreText.setFont(mFont); mScoreText.setCharacterSize(24); mScoreText.setFillColor(sf::Color::White); mScoreText.setPosition(10.f, 10.f);
    mLevelText.setFont(mFont); mLevelText.setCharacterSize(24); mLevelText.setFillColor(sf::Color::White); mLevelText.setPosition(700.f, 10.f);
    mHealthBarBack.setSize({200.f, 20.f}); mHealthBarBack.setFillColor({50, 50, 50}); mHealthBarBack.setPosition(300.f, 10.f);
    mHealthBarFront.setSize({200.f, 20.f}); mHealthBarFront.setFillColor(sf::Color::Red); mHealthBarFront.setPosition(300.f, 10.f);
    mPlayer1ScoreText.setFont(mFont); mPlayer1ScoreText.setCharacterSize(24); mPlayer1ScoreText.setFillColor(sf::Color::Green); mPlayer1ScoreText.setPosition(10.f, 10.f);
    mPlayer2ScoreText.setFont(mFont); mPlayer2ScoreText.setCharacterSize(24); mPlayer2ScoreText.setFillColor(sf::Color::Blue); mPlayer2ScoreText.setPosition(700.f, 10.f);
    // Menu
    mMenuTitle.setFont(mFont); mMenuTitle.setCharacterSize(50); mMenuTitle.setFillColor(sf::Color::Yellow); mMenuTitle.setString("Tank-o-box"); mMenuTitle.setOrigin(mMenuTitle.getLocalBounds().width / 2, mMenuTitle.getLocalBounds().height / 2); mMenuTitle.setPosition(400.f, 100.f);
    mMenuPlay.setFont(mFont); mMenuPlay.setCharacterSize(30); mMenuPlay.setFillColor(sf::Color::White); mMenuPlay.setString("Single Player"); mMenuPlay.setOrigin(mMenuPlay.getLocalBounds().width / 2, mMenuPlay.getLocalBounds().height / 2); mMenuPlay.setPosition(400.f, 250.f);
    mMenuMultiplayer.setFont(mFont); mMenuMultiplayer.setCharacterSize(30); mMenuMultiplayer.setFillColor(sf::Color::White); mMenuMultiplayer.setString("Local Multiplayer"); mMenuMultiplayer.setOrigin(mMenuMultiplayer.getLocalBounds().width / 2, mMenuMultiplayer.getLocalBounds().height / 2); mMenuMultiplayer.setPosition(400.f, 320.f);
    mMenuHighScores.setFont(mFont); mMenuHighScores.setCharacterSize(30); mMenuHighScores.setFillColor(sf::Color::White); mMenuHighScores.setString("High Scores"); mMenuHighScores.setOrigin(mMenuHighScores.getLocalBounds().width / 2, mMenuHighScores.getLocalBounds().height / 2); mMenuHighScores.setPosition(400.f, 390.f);
    mMenuQuit.setFont(mFont); mMenuQuit.setCharacterSize(30); mMenuQuit.setFillColor(sf::Color::White); mMenuQuit.setString("Quit"); mMenuQuit.setOrigin(mMenuQuit.getLocalBounds().width / 2, mMenuQuit.getLocalBounds().height / 2); mMenuQuit.setPosition(400.f, 460.f);
    // Screens
    mGameOverText.setFont(mFont); mGameOverText.setCharacterSize(50); mGameOverText.setFillColor(sf::Color::Red); mGameOverText.setString("GAME OVER"); mGameOverText.setOrigin(mGameOverText.getLocalBounds().width / 2, mGameOverText.getLocalBounds().height / 2); mGameOverText.setPosition(400.f, 300.f);
    mMPGameOverText.setFont(mFont); mMPGameOverText.setCharacterSize(50); mMPGameOverText.setFillColor(sf::Color::Yellow); mMPGameOverText.setPosition(400.f, 300.f);
    mPausedText.setFont(mFont); mPausedText.setCharacterSize(50); mPausedText.setFillColor(sf::Color::White); mPausedText.setString("PAUSED"); mPausedText.setOrigin(mPausedText.getLocalBounds().width / 2, mPausedText.getLocalBounds().height / 2); mPausedText.setPosition(400.f, 300.f);
    mHighScoresTitle.setFont(mFont); mHighScoresTitle.setCharacterSize(40); mHighScoresTitle.setFillColor(sf::Color::Yellow); mHighScoresTitle.setString("High Scores"); mHighScoresTitle.setOrigin(mHighScoresTitle.getLocalBounds().width / 2, mHighScoresTitle.getLocalBounds().height / 2); mHighScoresTitle.setPosition(400.f, 50.f);
    mEnterNamePrompt.setFont(mFont); mEnterNamePrompt.setCharacterSize(30); mEnterNamePrompt.setFillColor(sf::Color::White); mEnterNamePrompt.setString("New High Score! Enter name (3 chars):"); mEnterNamePrompt.setOrigin(mEnterNamePrompt.getLocalBounds().width / 2, mEnterNamePrompt.getLocalBounds().height / 2); mEnterNamePrompt.setPosition(400.f, 200.f);
    mPlayerNameText.setFont(mFont); mPlayerNameText.setCharacterSize(40); mPlayerNameText.setFillColor(sf::Color::Yellow); mPlayerNameText.setPosition(350.f, 300.f);
}

void Game::resetGame(bool resetScores)
{
    if(resetScores) {
        mScore = 0;
        mPlayer1Score = 0;
        mPlayer2Score = 0;
    }
    int levelToLoad = (mGameState == GameState::Multiplayer) ? 0 : 1;
    mLevel.load(levelToLoad);

    mPlayer1.setPosition(mLevel.getPlayer1SpawnPoint());
    mPlayer1.heal(100);
    if (mGameState == GameState::Multiplayer) {
        mPlayer2.setPosition(mLevel.getPlayer2SpawnPoint());
        mPlayer2.heal(100);
    }

    spawnEnemies();
    mBullets.clear();
    mPowerUps.clear();
}

void Game::resetRound()
{
    mPlayer1.setPosition(mLevel.getPlayer1SpawnPoint());
    mPlayer1.heal(100);
    mPlayer2.setPosition(mLevel.getPlayer2SpawnPoint());
    mPlayer2.heal(100);
    mBullets.clear();
}

void Game::renderUI()
{
    mScoreText.setString("Score: " + std::to_string(mScore));
    mLevelText.setString("Level: 1");
    float healthPercent = static_cast<float>(mPlayer1.getHealth()) / 100.f;
    mHealthBarFront.setSize(sf::Vector2f(200.f * healthPercent, 20.f));
    mWindow.draw(mScoreText);
    mWindow.draw(mLevelText);
    mWindow.draw(mHealthBarBack);
    mWindow.draw(mHealthBarFront);
}

void Game::spawnEnemies()
{
    if (mGameState == GameState::Multiplayer) {
        mEnemies.clear();
        return;
    }
    mEnemies.clear();
    for (const auto& sp : mLevel.getSpawnPoints()) {
        std::unique_ptr<Enemy> enemy;
        switch (sp.type) {
            case 'G': enemy = std::make_unique<Grunt>(); break;
            case 'S': enemy = std::make_unique<Scout>(); break;
            case 'R': enemy = std::make_unique<Rusher>(); break;
            case 'N': enemy = std::make_unique<Sniper>(); break;
            case 'H': enemy = std::make_unique<Heavy>(); break;
        }
        if (enemy) {
            enemy->setPosition(sp.position);
            enemy->setPlayerTarget(&mPlayer1);
            mEnemies.push_back(std::move(enemy));
        }
    }
}