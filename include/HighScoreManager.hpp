#ifndef HIGHSCOREMANAGER_HPP
#define HIGHSCOREMANAGER_HPP

#include "Score.hpp"
#include <vector>
#include <string>

/**
 * @class HighScoreManager
 * @brief Handles loading, saving, and managing high scores.
 *
 * This class provides an interface to persist high scores to a text file.
 * It maintains a sorted list of the top scores and can check if a new score
 * qualifies for the leaderboard.
 */
class HighScoreManager {
public:
    HighScoreManager(const std::string& filename = "scores.txt");

    /// @brief Loads scores from the specified file into memory.
    void loadScores();

    /// @brief Saves the current list of high scores to the file.
    void saveScores();

    /// @brief Checks if a given score is high enough to be on the leaderboard.
    bool isHighScore(int score) const;

    /// @brief Adds a new score to the list, sorts it, and saves it.
    void addScore(const std::string& name, int score);

    /// @brief Returns a constant reference to the list of scores.
    const std::vector<ScoreEntry>& getScores() const;

private:
    std::string m_filename;
    std::vector<ScoreEntry> m_scores;
    const size_t m_maxScores = 5;
};

#endif // HIGHSCOREMANAGER_HPP