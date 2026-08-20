#pragma once
#include "Question.h"
#include "LoggedUser.h"
#include "IDatabase.h"
#include "JsonResponsePacketSerializer.h"
#include <vector>
#include <map>

struct GameData
{
    unsigned int currentQuestionIndex = 0;
    unsigned int correctAnswerCount = 0;
    unsigned int wrongAnswerCount = 0;
    double averageAnswerTime = 0.0;
    double totalAnswerTime = 0.0;
    unsigned int answersSubmitted = 0;
    time_t questionSentTime = 0;
};

class Game {
public:
    Game(std::vector<Question> questions, std::vector<std::string> players, int gameId);

    GetQuestionResponse getQuestionForUser(LoggedUser user);
    unsigned int submitAnswer(LoggedUser user, unsigned int answerId, time_t receptionTime);
    void removePlayer(LoggedUser user);
    void submitGameStatsToDB(IDatabase& db);
    std::vector<PlayerResults> getResults() const;
    int getGameId() const { return m_gameId; }
    bool isGameOver() const;
    bool isStatsSubmitted() const { return m_isStatsSubmitted; }
    void setStatsSubmitted(bool submitted) { m_isStatsSubmitted = submitted; }

private:
    std::vector<Question> m_questions;
    std::map<LoggedUser, GameData> m_players;
    int m_gameId;
    bool m_isStatsSubmitted = false;
};