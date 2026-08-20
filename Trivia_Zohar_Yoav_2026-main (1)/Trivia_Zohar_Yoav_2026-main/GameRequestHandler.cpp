#include "GameRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"
#include <iostream>
#include <set>

GameRequestHandler::GameRequestHandler(int gameId, LoggedUser user, GameManager& gameManager, RequestHandlerFactory& factory)
    : m_gameId(gameId), m_user(user), m_gameManager(gameManager), m_handlerFactory(factory) {
}

bool GameRequestHandler::isRequestRelevant(RequestInfo info)
{
    return info.id == 115 || info.id == 116 || info.id == 117 || info.id == 118;
}

RequestResult GameRequestHandler::handleRequest(RequestInfo info)
{
    std::cout << "DEBUG GameRequestHandler: id=" << info.id << " gameId=" << m_gameId << std::endl;
    if (!isRequestRelevant(info))
        return { JsonResponsePacketSerializer::serializeResponse(ErrorResponse{"Invalid Request"}), nullptr };
    switch (info.id)
    {
    case 115: return leaveGame(info);
    case 116: return getQuestion(info);
    case 117: return submitAnswer(info);
    case 118: return getGameResults(info);
    default:
        return { JsonResponsePacketSerializer::serializeResponse(ErrorResponse{"Unknown"}), nullptr };
    }
}

RequestResult GameRequestHandler::getQuestion(RequestInfo info)
{
    std::cout << "DEBUG getQuestion: gameId=" << m_gameId << std::endl;
    Game& game = m_gameManager.getGame(m_gameId);
    GetQuestionResponse res = game.getQuestionForUser(m_user);
    std::cout << "DEBUG getQuestion: status=" << res.status << std::endl;
    return { JsonResponsePacketSerializer::serializeResponse(res), nullptr };
}

RequestResult GameRequestHandler::submitAnswer(RequestInfo info)
{
    SubmitAnswerRequest req = JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(info.buffer);
    Game& game = m_gameManager.getGame(m_gameId);
    unsigned int correctId = game.submitAnswer(m_user, req.answerId, std::time(nullptr));
    SubmitAnswerResponse res{ 1, correctId };
    return { JsonResponsePacketSerializer::serializeResponse(res), nullptr };
}

RequestResult GameRequestHandler::leaveGame(RequestInfo info)
{
    LeaveGameResponse res{ 1 };
    return { JsonResponsePacketSerializer::serializeResponse(res),
             (IRequestHandler*)m_handlerFactory.createMenuRequestHandler(m_user) };
}

RequestResult GameRequestHandler::getGameResults(RequestInfo info)
{
    Game& game = m_gameManager.getGame(m_gameId);

    if (!game.isGameOver())
    {
        GetGameResultsResponse res{ 0, {} };
        return { JsonResponsePacketSerializer::serializeResponse(res), nullptr };
    }
    if (!game.isStatsSubmitted()) {
        game.submitGameStatsToDB(m_handlerFactory.getDatabase());
        game.setStatsSubmitted(true); 
    }

    GetGameResultsResponse res{ 1, game.getResults() };
    return { JsonResponsePacketSerializer::serializeResponse(res), nullptr };
}