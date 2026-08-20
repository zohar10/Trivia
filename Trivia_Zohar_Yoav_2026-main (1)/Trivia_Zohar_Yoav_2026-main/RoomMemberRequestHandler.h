#pragma once
#include "IRequestHandler.h"
#include "Room.h"
#include "LoggedUser.h"
#include "RoomManager.h"

class RequestHandlerFactory;

class RoomMemberRequestHandler : public IRequestHandler
{
public:
    RoomMemberRequestHandler(Room& room, LoggedUser user, RoomManager& roomManager, RequestHandlerFactory& factory);
    bool isRequestRelevant(RequestInfo info) override;
    RequestResult handleRequest(RequestInfo info) override;
    std::string getUsername() const { return m_user.getUsername(); }

private:
    RequestResult leaveRoom(RequestInfo info);
    RequestResult getRoomState(RequestInfo info);

    Room& m_room;
    LoggedUser m_user;
    RoomManager& m_roomManager;
    RequestHandlerFactory& m_handlerFactory;
};