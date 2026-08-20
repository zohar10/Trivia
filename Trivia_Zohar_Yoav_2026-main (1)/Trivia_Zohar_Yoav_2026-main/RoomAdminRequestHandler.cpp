#include "RoomAdminRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "JsonResponsePacketSerializer.h"

RoomAdminRequestHandler::RoomAdminRequestHandler(Room& room, LoggedUser user, RoomManager& roomManager, RequestHandlerFactory& factory)
    : m_room(room), m_user(user), m_roomManager(roomManager), m_handlerFactory(factory) {
}

bool RoomAdminRequestHandler::isRequestRelevant(RequestInfo info)
{
    return info.id == 111 || info.id == 112 || info.id == 114;
}

RequestResult RoomAdminRequestHandler::handleRequest(RequestInfo info)
{
    if (!isRequestRelevant(info))
        return { JsonResponsePacketSerializer::serializeResponse(ErrorResponse{"Invalid Request"}), nullptr };

    switch (info.id)
    {
    case 111: return closeRoom(info);
    case 112: return startGame(info);
    case 114: return getRoomState(info);
    default:
        return { JsonResponsePacketSerializer::serializeResponse(ErrorResponse{"Unknown"}), nullptr };
    }
}

RequestResult RoomAdminRequestHandler::closeRoom(RequestInfo info)
{
    m_room.setClosed();
    CloseRoomResponse res{ 1 };
    return { JsonResponsePacketSerializer::serializeResponse(res),
             (IRequestHandler*)m_handlerFactory.createMenuRequestHandler(m_user) };
}
RequestResult RoomAdminRequestHandler::startGame(RequestInfo info)
{
    m_room.setGameBegun();
    StartGameResponse res{ 1 };
    Game& newGame = m_handlerFactory.getGameManager().createGame(m_room);
    return { JsonResponsePacketSerializer::serializeResponse(res),
             (IRequestHandler*)m_handlerFactory.createGameRequestHandler(m_user, newGame) };
}

RequestResult RoomAdminRequestHandler::getRoomState(RequestInfo info)
{
    RoomData data = m_room.getRoomData();
    GetRoomStateResponse res;
    res.status = 1;
    res.hasGameBegun = m_room.getHasGameBegun();
    res.players = m_room.getAllUsers();
    res.answerCount = data.numOfQuestionsInGame;
    res.answerTimeout = data.timePerQuestion;
    return { JsonResponsePacketSerializer::serializeResponse(res), nullptr };
}