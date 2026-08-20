#pragma once
#include "IDatabase.h"
#include "LoginManager.h"
#include "RoomManager.h"
#include "StatisticsManager.h"
#include "GameManager.h"
#include "LoggedUser.h"
#include "Room.h"

class LoginRequestHandler;
class MenuRequestHandler;
class RoomAdminRequestHandler;
class RoomMemberRequestHandler;
class GameRequestHandler;
class Game;

class RequestHandlerFactory
{
public:
    RequestHandlerFactory(IDatabase& database);

    LoginRequestHandler* createLoginRequestHandler();
    MenuRequestHandler* createMenuRequestHandler(const LoggedUser& user);
    RoomAdminRequestHandler* createRoomAdminRequestHandler(LoggedUser user, Room& room);
    RoomMemberRequestHandler* createRoomMemberRequestHandler(LoggedUser user, Room& room);
    GameRequestHandler* createGameRequestHandler(LoggedUser user, Game& game);
    LoginManager& getLoginManager();
    StatisticsManager& getStatisticsManager();
    RoomManager& getRoomManager();
    GameManager& getGameManager();
    IDatabase& getDatabase();

private:
    IDatabase& _database;
    LoginManager _loginManager;
    RoomManager _roomManager;
    StatisticsManager _statisticsManager;
    GameManager _gameManager;
};