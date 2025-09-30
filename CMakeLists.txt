cmake_minimum_required(VERSION 3.10)
project(Tankobox)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(Tankobox
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Tank.cpp
    src/Level.cpp
    src/Bullet.cpp
    src/Enemy.cpp
    src/Grunt.cpp
    src/Scout.cpp
    src/Rusher.cpp
    src/Sniper.cpp
    src/Heavy.cpp
    src/ParticleSystem.cpp
    src/PowerUp.cpp
    src/HighScoreManager.cpp
)

target_include_directories(Tankobox PRIVATE include)

target_link_libraries(Tankobox PRIVATE sfml-graphics sfml-window sfml-system)