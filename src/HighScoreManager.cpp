#include "HighScoreManager.hpp"
#include <fstream>
#include <algorithm>
#include <iostream>

HighScoreManager::HighScoreManager(const std::string& filename)
: m_filename(filename)
{
    loadScores();
}

void HighScoreManager::loadScores()
{
    std::ifstream file(m_filename);
    if (!file.is_open()) {
        // If the file doesn't exist, it's not an error. It will be created on save.
        return;
    }

    m_scores.clear();
    ScoreEntry entry;
    while (file >> entry.name >> entry.score)
    {
        m_scores.push_back(entry);
    }
}

void HighScoreManager::saveScores()
{
    std::ofstream file(m_filename);
    if (!file.is_open()) {
        // Handle error: could not open file for writing
        std::cerr << "Error: Could not save scores to " << m_filename << std::endl;
        return;
    }

    for (const auto& entry : m_scores)
    {
        file << entry.name << " " << entry.score << "\n";
    }
}

bool HighScoreManager::isHighScore(int score) const
{
    if (m_scores.size() < m_maxScores) {
        return true;
    }
    // The list is sorted, so the last element is the lowest score
    return score > m_scores.back().score;
}

void HighScoreManager::addScore(const std::string& name, int score)
{
    m_scores.push_back({name, score});

    // Sort scores in descending order
    std::sort(m_scores.begin(), m_scores.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
        return a.score > b.score;
    });

    // Keep only the top scores
    if (m_scores.size() > m_maxScores) {
        m_scores.resize(m_maxScores);
    }

    saveScores();
}

const std::vector<ScoreEntry>& HighScoreManager::getScores() const
{
    return m_scores;
}