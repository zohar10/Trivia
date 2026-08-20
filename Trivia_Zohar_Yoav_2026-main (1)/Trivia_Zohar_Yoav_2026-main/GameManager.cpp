#include "GameManager.h"

GameManager::GameManager(IDatabase& database) : m_database(database) {}

Game& GameManager::createGame(Room room)
{
    RoomData data = room.getRoomData();
    std::vector<Question> questions = m_database.getQuestions(data.numOfQuestionsInGame);
    Game newGame(questions, room.getAllUsers(), data.id); 
    m_games.push_back(newGame);
    return m_games.back();
}

void GameManager::deleteGame(int gameId)
{
    for (auto it = m_games.begin(); it != m_games.end(); ++it)
    {
        if (it->getGameId() == gameId)
        {
            m_games.erase(it);
            return;
        }
    }
}

Game& GameManager::getGame(int gameId)
{
    for (auto& game : m_games)
    {
        if (game.getGameId() == gameId)
            return game;
    }
    throw std::exception("Game not found");
}