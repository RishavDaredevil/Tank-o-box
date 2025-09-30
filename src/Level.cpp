#include "Level.hpp"

namespace {
    // G = Grunt, S = Scout, R = Rusher, N = Sniper, H = Heavy, 1 = Player1, 2 = Player2
    const std::vector<std::string> level1Layout = {
        "####################",
        "#1                 #",
        "#                  #",
        "#   G              #",
        "#                  #",
        "#         G        #",
        "#                  #",
        "#                  #",
        "#   G              #",
        "#                  #",
        "#         G        #",
        "#                  #",
        "#                  #",
        "#                  #",
        "####################"
    };

    const std::vector<std::string> level2Layout = {
        "####################",
        "#1                 #",
        "# ## # # ## # # ## #",
        "# R# # # G# # # #R #",
        "#### # # #  # # ####",
        "#  # # # #  # # #  #",
        "# ## ### ## ### ## #",
        "#         R        #",
        "# ## ### ## ### ## #",
        "#  # # # #  # # #  #",
        "#### # # # G# # ####",
        "#  # # # #  # # #  #",
        "# ## # # ## # # ## #",
        "#                  #",
        "####################"
    };

    const std::vector<std::string> level3Layout = {
        "####################",
        "#N#       S#       #",
        "# # ##### # #####  #",
        "#   # 1 #   #   #  #",
        "##### # ##### # ####",
        "#   # # # S # #    #",
        "# # ### # # ### ## #",
        "# #     # #     #  #",
        "# ### # # ### # ## #",
        "# # # #   # # #    #",
        "##### ##### # #### #",
        "#   #     #   # N# #",
        "# ##### ##### #### #",
        "#H                 #",
        "####################"
    };

    const std::vector<std::string> levelMPLayout = {
        "####################",
        "#1                 #",
        "# ##             ## #",
        "#                  #",
        "####  #       #  ####",
        "#                  #",
        "#   #  #     #  #   #",
        "#      #     #      #",
        "#   #  #     #  #   #",
        "#                  #",
        "####  #       #  ####",
        "#                  #",
        "# ##             ## #",
        "#                 2#",
        "####################"
    };
}

Level::Level() : mTileSize(40.f, 40.f), mPlayer1SpawnPoint(0,0), mPlayer2SpawnPoint(0,0) {
}

void Level::load(int levelNumber) {
    mWalls.clear();
    mSpawnPoints.clear();
    const std::vector<std::string>* layoutToLoad = &level1Layout;
    switch (levelNumber) {
        case 0: // Multiplayer
            layoutToLoad = &levelMPLayout;
            break;
        case 1:
            layoutToLoad = &level1Layout;
            break;
        case 2:
            layoutToLoad = &level2Layout;
            break;
        case 3:
            layoutToLoad = &level3Layout;
            break;
        default:
            layoutToLoad = &level1Layout;
            break;
    }
    setupLevel(*layoutToLoad);
}

void Level::draw(sf::RenderTarget& target) const {
    for (const auto& wall : mWalls) {
        target.draw(wall);
    }
}

const std::vector<sf::RectangleShape>& Level::getWalls() const {
    return mWalls;
}

const std::vector<SpawnPoint>& Level::getSpawnPoints() const {
    return mSpawnPoints;
}

sf::Vector2f Level::getPlayer1SpawnPoint() const {
    return mPlayer1SpawnPoint;
}

sf::Vector2f Level::getPlayer2SpawnPoint() const {
    return mPlayer2SpawnPoint;
}

void Level::setupLevel(const std::vector<std::string>& layout) {
    for (size_t y = 0; y < layout.size(); ++y) {
        for (size_t x = 0; x < layout[y].size(); ++x) {
            char tile = layout[y][x];
            sf::Vector2f position(x * mTileSize.x + mTileSize.x / 2, y * mTileSize.y + mTileSize.y / 2);

            if (tile == '#') {
                sf::RectangleShape wall(mTileSize);
                wall.setPosition(x * mTileSize.x, y * mTileSize.y);
                wall.setFillColor(sf::Color(100, 100, 100));
                mWalls.push_back(wall);
            } else if (tile == '1') {
                mPlayer1SpawnPoint = position;
            } else if (tile == '2') {
                mPlayer2SpawnPoint = position;
            } else if (tile == 'G' || tile == 'S' || tile == 'R' || tile == 'N' || tile == 'H') {
                mSpawnPoints.push_back({tile, position});
            }
        }
    }
}