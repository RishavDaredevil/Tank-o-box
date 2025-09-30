# Tank-o-box (C++ Edition)

This is a 2D, top-down arcade tank shooter built in C++ and SFML.

## Features

*   **Single Player Mode:** Fight through waves of diverse AI enemies across 3 unique levels.
*   **Local Multiplayer Mode:** A 1v1 deathmatch arena. First to 5 kills wins.
*   **Five Enemy Types:** Face off against Grunts, speedy Scouts, charging Rushers, stationary Snipers, and durable Heavies.
*   **Power-ups:** Collect Health Packs, activate a temporary Shield, or unleash a Spread Shot.
*   **High Score System:** Save your top 5 scores to a local file.
*   **Dynamic Art:** All visuals are procedurally generated using SFML shapes—no external image files are used.

## Dependencies

*   **C++17 Compiler:** A modern C++ compiler (like g++ or Clang) is required.
*   **CMake:** Version 3.10 or newer.
*   **SFML Library:** Version 2.5 or newer.

On Debian-based systems (like Ubuntu), you can install the dependencies with the following command:
```bash
sudo apt-get update && sudo apt-get install -y build-essential cmake libsfml-dev
```

## How to Build and Run

1.  **Clone the repository:**
    ```bash
    git clone <repository-url>
    cd <repository-directory>
    ```

2.  **Create a build directory:**
    ```bash
    mkdir build && cd build
    ```

3.  **Run CMake to configure the project:**
    ```bash
    cmake ..
    ```

4.  **Compile the source code:**
    ```bash
    make
    ```

5.  **Run the game:**
    The compiled executable, `Tankobox`, will be located in the `build` directory.
    ```bash
    ./Tankobox
    ```

## Controls

### Player 1 (Single Player & Multiplayer)
*   **Movement:** W, A, S, D
*   **Shoot:** Spacebar

### Player 2 (Multiplayer)
*   **Movement:** Arrow Keys
*   **Shoot:** Right Shift