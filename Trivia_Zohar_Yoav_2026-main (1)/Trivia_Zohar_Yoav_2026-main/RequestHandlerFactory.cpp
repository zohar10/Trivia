#include "RequestHandlerFactory.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"
#include "GameRequestHandler.h"

/*
Function: RequestHandlerFactory (Constructor)
Description: Initializes all the application's managers (Login, Room, Statistics)
             with the required database reference.
Input: IDatabase& database
Output: None
*/
RequestHandlerFactory::RequestHandlerFactory(IDatabase& database)
    : _database(database), _loginManager(database), _statisticsManager(database), _roomManager(), _gameManager(database)
{
}

/*
Function: createLoginRequestHandler
Description: Creates and returns a new LoginRequestHandler, passing it the LoginManager
             and a reference to the factory itself.
Input: None
Output: LoginRequestHandler*
*/
LoginRequestHandler* RequestHandlerFactory::createLoginRequestHandler()
{
    return new LoginRequestHandler(_loginManager, *this);
}

/*
Function: createMenuRequestHandler
Description: Creates and returns a new MenuRequestHandler, providing it with the
             current logged-in user and all necessary managers for menu operations.
Input: const LoggedUser& user
Output: MenuRequestHandler*
*/
MenuRequestHandler* RequestHandlerFactory::createMenuRequestHandler(const LoggedUser& user)
{
    return new MenuRequestHandler(user, _roomManager, _statisticsManager, *this);
}

/*
Function: getLoginManager
Description: Provides access to the centralized LoginManager instance.
Input: None
Output: LoginManager&
*/
LoginManager& RequestHandlerFactory::getLoginManager()
{
    return _loginManager;
}

/*
Function: getStatisticsManager
Description: Provides access to the centralized StatisticsManager instance.
Input: None
Output: StatisticsManager&
*/
StatisticsManager& RequestHandlerFactory::getStatisticsManager()
{
    return _statisticsManager;
}

/*
Function: getRoomManager
Description: Provides access to the centralized RoomManager instance.
Input: None
Output: RoomManager&
*/
RoomManager& RequestHandlerFactory::getRoomManager()
{
    return _roomManager;
}

RoomAdminRequestHandler* RequestHandlerFactory::createRoomAdminRequestHandler(LoggedUser user, Room& room)
{
    return new RoomAdminRequestHandler(room, user, _roomManager, *this);
}

RoomMemberRequestHandler* RequestHandlerFactory::createRoomMemberRequestHandler(LoggedUser user, Room& room)
{
    return new RoomMemberRequestHandler(room, user, _roomManager, *this);
}

GameRequestHandler* RequestHandlerFactory::createGameRequestHandler(LoggedUser user, Game& game)
{
    return new GameRequestHandler(game.getGameId(), user, _gameManager, *this);
}

GameManager& RequestHandlerFactory::getGameManager()
{
    return _gameManager;
}

IDatabase& RequestHandlerFactory::getDatabase()
{
    return _database;
}