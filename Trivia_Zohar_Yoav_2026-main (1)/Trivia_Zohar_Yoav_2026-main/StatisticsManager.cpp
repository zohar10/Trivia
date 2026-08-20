#include "StatisticsManager.h"

StatisticsManager::StatisticsManager(IDatabase& database) : m_database(database)
{
}

/*
Function: getUserStatistics
Description: Collects all stats for a specific user and returns them as strings
*/
std::vector<std::string> StatisticsManager::getUserStatistics(std::string username)
{
    std::vector<std::string> stats;
    stats.push_back("Games played: " + std::to_string(m_database.getNumOfPlayerGames(username)));
    stats.push_back("Total answers: " + std::to_string(m_database.getNumOfTotalAnswers(username)));
    stats.push_back("Correct answers: " + std::to_string(m_database.getNumOfCorrectAnswers(username)));
    stats.push_back("Average time: " + std::to_string(m_database.getPlayerAverageAnswerTime(username)));

    return stats;
}

/*
Function: getHighScore
Description: Returns the top 5 scores from the DB
*/
std::vector<std::string> StatisticsManager::getHighScore()
{
    return m_database.getHighScores();
}