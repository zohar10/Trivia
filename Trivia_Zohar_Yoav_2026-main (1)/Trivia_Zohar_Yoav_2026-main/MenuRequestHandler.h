#ifndef MENU_REQUEST_HANDLER_H
#define MENU_REQUEST_HANDLER_H

#include "IRequestHandler.h"
#include "LoggedUser.h"
#include "RoomManager.h"
#include "StatisticsManager.h"
#include <vector>

class RequestHandlerFactory;

class MenuRequestHandler : public IRequestHandler
{
public:
    MenuRequestHandler(const LoggedUser& user, RoomManager& roomManager, StatisticsManager& statsManager, RequestHandlerFactory& factory);
    virtual ~MenuRequestHandler() = default;
    virtual bool isRequestRelevant(RequestInfo info) override;
    virtual RequestResult handleRequest(RequestInfo info) override;

private:
    LoggedUser _user;
    RoomManager& _roomManager;
    StatisticsManager& _statisticsManager;
    RequestHandlerFactory& _handlerFactory;
    RequestResult logout(RequestInfo info);
    RequestResult getRooms(RequestInfo info);
    RequestResult getPlayersInRoom(RequestInfo info);
    RequestResult getPersonalStats(RequestInfo info);
    RequestResult getHighScores(RequestInfo info);
    RequestResult joinRoom(RequestInfo info);
    RequestResult createRoom(RequestInfo info);
};

#endif