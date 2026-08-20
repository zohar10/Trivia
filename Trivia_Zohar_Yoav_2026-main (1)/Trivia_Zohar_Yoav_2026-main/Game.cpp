#include "Game.h"
#include <iostream>

Game::Game(std::vector<Question> questions, std::vector<std::string> players, int gameId)
    : m_questions(questions), m_gameId(gameId)
{
    for (const auto& username : players)
    {
        m_players[LoggedUser(username)] = GameData();
    }
}

GetQuestionResponse Game::getQuestionForUser(LoggedUser user)
{
    std::cout << "DEBUG getQuestionForUser: questions=" << m_questions.size()
        << " players=" << m_players.size() << std::endl;
    GetQuestionResponse res;
    GameData& data = m_players[user];

    if (data.currentQuestionIndex >= m_questions.size())
    {
        res.status = 0; 
        return res;
    }

    Question& q = m_questions[data.currentQuestionIndex];
    res.status = 1;
    res.question = q.getQuestion();

    std::vector<std::string> possibleAnswers = q.getPossibleAnswers();
    for (unsigned int i = 0; i < possibleAnswers.size(); i++)
    {
        res.answers[i] = possibleAnswers[i];
    }
    data.questionSentTime = std::time(nullptr);
    return res;
}

unsigned int Game::submitAnswer(LoggedUser user, unsigned int answerId, time_t receptionTime)
{
    GameData& data = m_players[user];
    Question& q = m_questions[data.currentQuestionIndex];
    unsigned int correctId = q.getCorrectAnswerId();

    if (answerId == (unsigned int)correctId)
        data.correctAnswerCount++;
    else
        data.wrongAnswerCount++;

    double answerTime = std::difftime(receptionTime, data.questionSentTime);
    data.answersSubmitted++;
    data.totalAnswerTime += answerTime;
    data.averageAnswerTime = data.totalAnswerTime / data.answersSubmitted;
    data.currentQuestionIndex++;

    return correctId;
}

void Game::removePlayer(LoggedUser user)
{
    m_players.erase(user);
}

std::vector<PlayerResults> Game::getResults() const
{
    std::vector<PlayerResults> results;
    for (const auto& pair : m_players)
    {
        PlayerResults pr;
        pr.username = pair.first.getUsername();
        pr.correctAnswerCount = pair.second.correctAnswerCount;
        pr.wrongAnswerCount = pair.second.wrongAnswerCount;
        pr.averageAnswerTime = pair.second.averageAnswerTime;
        results.push_back(pr);
    }
    return results;
}

bool Game::isGameOver() const
{
    for (const auto& pair : m_players)
    {
        if (pair.second.currentQuestionIndex < m_questions.size())
            return false;
    }
    return true;
}
void Game::submitGameStatsToDB(IDatabase& db)
{
    if (m_isStatsSubmitted)
        return;

    for (const auto& pair : m_players)
    {
        db.submitGameStatistics(
            pair.first.getUsername(),
            pair.second.correctAnswerCount,
            pair.second.correctAnswerCount + pair.second.wrongAnswerCount,
            pair.second.averageAnswerTime,
            m_gameId
        );
    }
    m_isStatsSubmitted = true;
}