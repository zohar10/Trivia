#include "RoomMemberRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "JsonResponsePacketSerializer.h"
#include "GameRequestHandler.h"

RoomMemberRequestHandler::RoomMemberRequestHandler(Room& room, LoggedUser user, RoomManager& roomManager, RequestHandlerFactory& factory)
    : m_room(room), m_user(user), m_roomManager(roomManager), m_handlerFactory(factory) {
}

bool RoomMemberRequestHandler::isRequestRelevant(RequestInfo info)
{
    return info.id == 113 || info.id == 114;
}

RequestResult RoomMemberRequestHandler::handleRequest(RequestInfo info)
{
    if (!isRequestRelevant(info))
        return { JsonResponsePacketSerializer::serializeResponse(ErrorResponse{"Invalid Request"}), nullptr };

    switch (info.id)
    {
    case 113: return leaveRoom(info);
    case 114: return getRoomState(info);
    default:
        return { JsonResponsePacketSerializer::serializeResponse(ErrorResponse{"Unknown"}), nullptr };
    }
}

RequestResult RoomMemberRequestHandler::leaveRoom(RequestInfo info)
{
    m_room.removeUser(m_user);
    LeaveRoomResponse res{ 1 };
    return { JsonResponsePacketSerializer::serializeResponse(res),
             (IRequestHandler*)m_handlerFactory.createMenuRequestHandler(m_user) };
}

RequestResult RoomMemberRequestHandler::getRoomState(RequestInfo info)
{
    RoomData data = m_room.getRoomData();
    GetRoomStateResponse res;
    res.status = data.isActive;
    res.hasGameBegun = m_room.getHasGameBegun();
    res.players = m_room.getAllUsers();
    res.answerCount = data.numOfQuestionsInGame;
    res.answerTimeout = data.timePerQuestion;

    IRequestHandler* nextHandler = nullptr;
    if (m_room.getHasGameBegun())
    {
        Game& game = m_handlerFactory.getGameManager().getGame(data.id);
        nextHandler = m_handlerFactory.createGameRequestHandler(m_user, game);
    }

    return { JsonResponsePacketSerializer::serializeResponse(res), nextHandler };
}