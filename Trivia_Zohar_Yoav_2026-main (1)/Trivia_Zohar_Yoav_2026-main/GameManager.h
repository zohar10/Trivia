#pragma once
#include "IDatabase.h"
#include "Game.h"
#include <vector>

class GameManager
{
public:
    GameManager(IDatabase& database);
    Game& createGame(Room room);
    void deleteGame(int gameId);
    Game& getGame(int gameId);

private:
    IDatabase& m_database;
    std::vector<Game> m_games;
    int m_gameIdCounter = 0;
};