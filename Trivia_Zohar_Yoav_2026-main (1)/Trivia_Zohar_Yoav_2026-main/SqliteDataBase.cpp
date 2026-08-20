#include "SqliteDataBase.h"
#include <iostream>
#include <algorithm> 
#include <random>   
#include <vector>


/*
Function: SqliteDataBase Destructor
Description: Closes the database connection before object destruction
Input: None
Output: None
*/
SqliteDataBase::~SqliteDataBase()
{
    sqlite3_stmt* stmt = nullptr;
    close();
}

/*
Function: open
Description: Opens a connection to the SQLite database file
Input: None
Output: None
*/
void SqliteDataBase::open()
{
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_open("triviaDB.db", &_db) != SQLITE_OK)
    {
        std::cerr << "Failed to open DB" << std::endl;
    }
    else {
        std::cout << "DEBUG: Database connection OPENED." << std::endl;
    }
}

/*
Function: close
Description: Safely closes the database connection and nullifies the pointer
Input: None
Output: None
*/
void SqliteDataBase::close()
{
    sqlite3_close(_db);
    _db = nullptr;
    std::cout << "DEBUG: Database connection CLOSED." << std::endl;
}

/*
Function: doesUserExist
Description: Checks if a specific username already exists in the database
Input: const std::string& username
Output: bool (true if exists, false otherwise)
*/
bool SqliteDataBase::doesUserExist(const std::string& username)
{
    std::lock_guard<std::mutex> lock(_dbMutex);
    sqlite3_stmt* stmt = nullptr;
    std::string query = "SELECT username FROM users WHERE username = ?;";
    bool exists = false;
    if (sqlite3_prepare_v2(_db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
        if (sqlite3_step(stmt) == SQLITE_ROW) exists = true;
    }
    sqlite3_finalize(stmt);
    return exists;
}

/*
Function: doesPasswordMatch
Description: Verifies if the provided password matches the username in the DB
Input: const std::string& username, const std::string& password
Output: bool (true if matches, false otherwise)
*/
bool SqliteDataBase::doesPasswordMatch(const std::string& username, const std::string& password)
{
    std::lock_guard<std::mutex> lock(_dbMutex);
    sqlite3_stmt* stmt = nullptr;
    std::string query = "SELECT password FROM users WHERE username = ? AND password = ?;";
    bool match = false;
    if (sqlite3_prepare_v2(_db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_STATIC);
        if (sqlite3_step(stmt) == SQLITE_ROW) match = true;
    }
    sqlite3_finalize(stmt);
    return match;
}

/*
Function: addNewUser
Description: Inserts a new user record into the users table and ensures write to disk
Input: const std::string& username, const std::string& password, const std::string& email
Output: None
*/
void SqliteDataBase::addNewUser(const std::string& username, const std::string& password, const std::string& email)
{
    std::lock_guard<std::mutex> lock(_dbMutex);
    sqlite3_stmt* stmt = nullptr;
    std::string query = "INSERT INTO users (username, password, email) VALUES (?, ?, ?);";

    if (sqlite3_prepare_v2(_db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 3, email.c_str(), -1, SQLITE_STATIC);
        if (sqlite3_step(stmt) != SQLITE_DONE) {
            std::cerr << "Failed to insert user: " << sqlite3_errmsg(_db) << std::endl;
        }
        else {
            std::cout << "User " << username << " successfully committed to triviaDB.db" << std::endl;
        }
    }
    else {
        std::cerr << "Failed to prepare INSERT statement: " << sqlite3_errmsg(_db) << std::endl;
    }

    sqlite3_finalize(stmt);
}

/*
Function: SqliteDataBase Constructor
Description: Opens connection and creates users, questions AND statistics tables
Input: None
Output: None
*/
SqliteDataBase::SqliteDataBase() : _db(nullptr)
{
    sqlite3_stmt* stmt = nullptr;
    std::lock_guard<std::mutex> lock(_dbMutex);
    open();
    if (!_db)
        return;
    std::string usersTable = "CREATE TABLE IF NOT EXISTS users ("
        "username TEXT PRIMARY KEY NOT NULL, "
        "password TEXT NOT NULL, "
        "email TEXT NOT NULL);";
    std::string questionsTable = "CREATE TABLE IF NOT EXISTS questions ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, "
        "question TEXT NOT NULL, "
        "correct_ans TEXT NOT NULL, "
        "ans2 TEXT NOT NULL, "
        "ans3 TEXT NOT NULL, "
        "ans4 TEXT NOT NULL);";
    std::string statsTable = "CREATE TABLE IF NOT EXISTS statistics ("
        "username TEXT NOT NULL, "
        "game_id INTEGER, "
        "is_correct INTEGER, "
        "answer_time REAL, "
        "FOREIGN KEY(username) REFERENCES users(username));";
    char* errMessage = nullptr;
    sqlite3_exec(_db, usersTable.c_str(), nullptr, nullptr, &errMessage);
    sqlite3_exec(_db, questionsTable.c_str(), nullptr, nullptr, &errMessage);
    sqlite3_exec(_db, statsTable.c_str(), nullptr, nullptr, &errMessage);
    if (errMessage)
    {
        sqlite3_free(errMessage);
    }
    insertQuestionsIfEmpty();
}

/*
Function: getQuestions
Description: Fetches 'amount' of random questions from the DB
Input: int amount
Output: std::vector<Question>
*/
std::vector<Question> SqliteDataBase::getQuestions(int amount)
{
    sqlite3_stmt* stmt = nullptr;
    std::lock_guard<std::mutex> lock(_dbMutex);
    std::vector<Question> questionsList;
    if (!_db)
        return questionsList;
    std::string query = "SELECT question, correct_ans, ans2, ans3, ans4 FROM questions ORDER BY RANDOM() LIMIT ?;";
    if (sqlite3_prepare_v2(_db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, amount);

        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            std::string qText = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            std::string correct = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            std::string a2 = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            std::string a3 = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            std::string a4 = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            std::vector<std::string> answers = { correct, a2, a3, a4 };
            std::random_device rd;
            std::mt19937 g(rd());
            std::shuffle(answers.begin(), answers.end(), g);
            int correctId = 0;
            for (int i = 0; i < 4; i++) {
                if (answers[i] == correct) {
                    correctId = i;
                    break;
                }
            }
            questionsList.push_back(Question(qText, answers, correctId));
        }
    }
    if (stmt != nullptr)
    {
        sqlite3_finalize(stmt);
    }
    return questionsList;
}

/*
Function: getPlayerAverageAnswerTime
Description: Calculates the average time a player took to answer questions
Input: const std::string& username
Output: double (average time)
*/
double SqliteDataBase::getPlayerAverageAnswerTime(const std::string& username)
{
    std::lock_guard<std::mutex> lock(_dbMutex);
    sqlite3_stmt* stmt = nullptr;
    double avgTime = 0.0;
    std::string query = "SELECT AVG(answer_time) FROM statistics WHERE username = ?;";
    if (sqlite3_prepare_v2(_db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            avgTime = sqlite3_column_double(stmt, 0);
        }
    }
    if (stmt != nullptr)
    {
        sqlite3_finalize(stmt);
    }
    return avgTime;
}

/*
Function: getNumOfCorrectAnswers
Description: Returns total number of correct answers for a player
Input: const std::string& username
Output: int
*/
int SqliteDataBase::getNumOfCorrectAnswers(const std::string& username)
{
    std::lock_guard<std::mutex> lock(_dbMutex);
    sqlite3_stmt* stmt = nullptr;;
    int count = 0;
    std::string query = "SELECT COUNT(*) FROM statistics WHERE username = ? AND is_correct = 1;";
    if (sqlite3_prepare_v2(_db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            count = sqlite3_column_int(stmt, 0);
        }
    }
    if (stmt != nullptr)
    {
        sqlite3_finalize(stmt);
    }
    return count;
}

/*
Function: getNumOfTotalAnswers
Description: Returns the total number of answers (correct and incorrect) by a player
Input: const std::string& username
Output: int
*/
int SqliteDataBase::getNumOfTotalAnswers(const std::string& username)
{
    std::lock_guard<std::mutex> lock(_dbMutex);
    sqlite3_stmt* stmt = nullptr;
    int count = 0;
    std::string query = "SELECT COUNT(*) FROM statistics WHERE username = ?;";
    if (sqlite3_prepare_v2(_db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            count = sqlite3_column_int(stmt, 0);
        }
    }
    if (stmt != nullptr)
    {
        sqlite3_finalize(stmt);
    }
    return count;
}

/*
Function: getNumOfPlayerGames
Description: Returns how many unique games the user has participated in
Input: const std::string& username
Output: int
*/
int SqliteDataBase::getNumOfPlayerGames(const std::string& username)
{
    std::lock_guard<std::mutex> lock(_dbMutex);
    sqlite3_stmt* stmt = nullptr;
    int count = 0;
    std::string query = "SELECT COUNT(DISTINCT game_id) FROM statistics WHERE username = ?;";
    if (sqlite3_prepare_v2(_db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            count = sqlite3_column_int(stmt, 0);
        }
    }
    if (stmt != nullptr)
    {
        sqlite3_finalize(stmt);
    }
    return count;
}

/*
Function: getHighScores
Description: Retrieves the top 5 players based on their performance score.
             Score Formula: (Correct Answers * 10) / Average Time
Input: None
Output: std::vector<std::string> (List of "Username: Score")
*/
std::vector<std::string> SqliteDataBase::getHighScores()
{
    std::lock_guard<std::mutex> lock(_dbMutex);
    std::vector<std::string> highScores;
    sqlite3_stmt* stmt = nullptr;
    std::string query =
        "SELECT username, (SUM(is_correct) * 10.0 / AVG(answer_time)) as score "
        "FROM statistics "
        "GROUP BY username "
        "ORDER BY score DESC "
        "LIMIT 5;";

    if (sqlite3_prepare_v2(_db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            std::string user = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            double score = sqlite3_column_double(stmt, 1);
            highScores.push_back(user + ": " + std::to_string((int)score));
        }
    }
    if (stmt != nullptr)
    {
        sqlite3_finalize(stmt);
    }
    return highScores;
}

int SqliteDataBase::submitGameStatistics(const std::string& username, int correctAnswers,
    int totalAnswers, double avgTime, int gameId)
{
    std::lock_guard<std::mutex> lock(_dbMutex);
    sqlite3_stmt* stmt = nullptr;
    std::string query = "INSERT INTO statistics (username, game_id, is_correct, answer_time) VALUES (?, ?, ?, ?);";

    int wrongAnswers = totalAnswers - correctAnswers;

    for (int i = 0; i < correctAnswers; i++)
    {
        if (sqlite3_prepare_v2(_db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
            sqlite3_bind_int(stmt, 2, gameId);
            sqlite3_bind_int(stmt, 3, 1);
            sqlite3_bind_double(stmt, 4, avgTime);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }
    for (int i = 0; i < wrongAnswers; i++)
    {
        if (sqlite3_prepare_v2(_db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
            sqlite3_bind_int(stmt, 2, gameId);
            sqlite3_bind_int(stmt, 3, 0);
            sqlite3_bind_double(stmt, 4, avgTime);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }
    return 1;
}

void SqliteDataBase::insertQuestionsIfEmpty()
{
    sqlite3_stmt* stmt = nullptr;
    std::string countQuery = "SELECT COUNT(*) FROM questions;";
    int count = 0;

    if (sqlite3_prepare_v2(_db, countQuery.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
            count = sqlite3_column_int(stmt, 0);
    }
    sqlite3_finalize(stmt);

    if (count > 0) return;

    // השאלות והתשובות תורגמו כאן לאנגלית
    std::vector<std::tuple<std::string, std::string, std::string, std::string, std::string>> questions = {
        {"What is the capital of France?", "Paris", "London", "Berlin", "Rome"},
        {"How many colors are in a rainbow?", "7", "5", "6", "8"},
        {"Who wrote Romeo and Juliet?", "Shakespeare", "Dickens", "Hemingway", "Tolstoy"},
        {"What is the largest planet?", "Jupiter", "Saturn", "Uranus", "Neptune"},
        {"How many seconds are in a minute?", "60", "100", "30", "120"},
        {"What color is the sky?", "Blue", "Green", "Red", "Yellow"},
        {"What is 5 times 5?", "25", "20", "30", "15"},
        {"Who painted the Mona Lisa?", "Leonardo da Vinci", "Picasso", "Michelangelo", "Raphael"},
        {"What is the chemical formula for water?", "H2O", "CO2", "NaCl", "O2"},
        {"How many days are in a standard year?", "365", "360", "364", "366"}
    };

    std::string insertQuery = "INSERT INTO questions (question, correct_ans, ans2, ans3, ans4) VALUES (?, ?, ?, ?, ?);";
    for (const auto& q : questions)
    {
        if (sqlite3_prepare_v2(_db, insertQuery.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, std::get<0>(q).c_str(), -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 2, std::get<1>(q).c_str(), -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 3, std::get<2>(q).c_str(), -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 4, std::get<3>(q).c_str(), -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 5, std::get<4>(q).c_str(), -1, SQLITE_STATIC);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }
    std::cout << "Questions inserted successfully!" << std::endl;
}