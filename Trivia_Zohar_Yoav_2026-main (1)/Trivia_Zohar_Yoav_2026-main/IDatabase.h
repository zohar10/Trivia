#pragma once
#include <vector>
#include <string>
#include "Question.h" 

class IDatabase {
public:
    virtual ~IDatabase() = default;
    virtual bool doesUserExist(const std::string& username) = 0;
    virtual bool doesPasswordMatch(const std::string& username, const std::string& password) = 0;
    virtual void addNewUser(const std::string& username, const std::string& password, const std::string& email) = 0;
    virtual std::vector<Question> getQuestions(int amount) = 0;
    virtual double getPlayerAverageAnswerTime(const std::string& username) = 0;
    virtual int getNumOfCorrectAnswers(const std::string& username) = 0;
    virtual int getNumOfTotalAnswers(const std::string& username) = 0;
    virtual int getNumOfPlayerGames(const std::string& username) = 0;
    virtual std::vector<std::string> getHighScores() = 0;
    virtual int submitGameStatistics(const std::string& username, int correctAnswers,
        int totalAnswers, double avgTime, int gameId) = 0;
};