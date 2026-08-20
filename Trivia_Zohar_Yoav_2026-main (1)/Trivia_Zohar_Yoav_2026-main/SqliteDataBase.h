#ifndef SQLITEDATABASE_H
#define SQLITEDATABASE_H

#include "IDatabase.h"
#include "sqlite3.h"
#include <string>
#include <mutex>

class SqliteDataBase : public IDatabase 
{
public:
    SqliteDataBase();
    ~SqliteDataBase();
    bool doesUserExist(const std::string& username) override;
    bool doesPasswordMatch(const std::string& username, const std::string& password) override;
    void addNewUser(const std::string& username, const std::string& password, const std::string& email) override;
    std::vector<Question> getQuestions(int amount) override;
    double getPlayerAverageAnswerTime(const std::string& username) override;
    int getNumOfCorrectAnswers(const std::string& username) override;
    int getNumOfTotalAnswers(const std::string& username) override;
    int getNumOfPlayerGames(const std::string& username) override;
    std::vector<std::string> getHighScores() override;
    int submitGameStatistics(const std::string& username, int correctAnswers,
    int totalAnswers, double avgTime, int gameId) override;
    void insertQuestionsIfEmpty();
private:
    sqlite3* _db;
    void open();
    void close();
    std::mutex _dbMutex;
};

#endif