#pragma once
#include "IRequestHandler.h"
#include "GameManager.h"
#include "LoggedUser.h"
#include <set>

class RequestHandlerFactory;

class GameRequestHandler : public IRequestHandler
{
public:
    GameRequestHandler(int gameId, LoggedUser user, GameManager& gameManager, RequestHandlerFactory& factory);
    bool isRequestRelevant(RequestInfo info) override;
    RequestResult handleRequest(RequestInfo info) override;
    std::string getUsername() const { return m_user.getUsername(); }

private:
    RequestResult getQuestion(RequestInfo info);
    RequestResult submitAnswer(RequestInfo info);
    RequestResult leaveGame(RequestInfo info);
    RequestResult getGameResults(RequestInfo info);

    int m_gameId;  
    LoggedUser m_user;
    GameManager& m_gameManager;
    RequestHandlerFactory& m_handlerFactory;
    std::set<int> m_gamesSubmitted;
};