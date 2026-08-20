#include "JsonResponsePacketSerializer.h"

/*
Function: buildBuffer
Description: A helper function that creates a protocol-compliant buffer (Code + Length + JSON)
Input: int code, json j
Output: std::vector<unsigned char>
*/
std::vector<unsigned char> JsonResponsePacketSerializer::buildBuffer(int code, json j)
{
    std::string s = j.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace);
    std::vector<unsigned char> buffer;

    buffer.push_back((unsigned char)code);

    unsigned int len = (unsigned int)s.length();
    unsigned int netLen = htonl(len);
    unsigned char* p = (unsigned char*)&netLen;
    for (int i = 0; i < 4; i++) buffer.push_back(p[i]);

    for (char c : s) buffer.push_back(c);

    return buffer;
}

/*
Function: serializeResponse (Error)
Description: Converts ErrorResponse struct to binary buffer
Input: const ErrorResponse& response
Output: std::vector<unsigned char>
*/
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const ErrorResponse& response)
{
    json j;
    j["message"] = response.message;
    return buildBuffer(100, j); 
}

/*
Function: serializeResponse (Logout)
Description: Converts LogoutResponse struct to binary buffer
Input: const LogoutResponse& response
Output: std::vector<unsigned char>
*/
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LogoutResponse& response)
{
    json j;
    j["status"] = response.status;
    return buildBuffer(101, j);
}

/*
Function: serializeResponse (GetRooms)
Description: Converts GetRoomsResponse struct to binary buffer with room list
Input: const GetRoomsResponse& response
Output: std::vector<unsigned char>
*/
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetRoomsResponse& response)
{
    json j;
    j["status"] = response.status;
    std::vector<std::string> roomNames;
    std::vector<unsigned int> roomIds;
    for (const auto& room : response.rooms)
    {
        roomNames.push_back(room.name);
        roomIds.push_back(room.id); 
    }
    j["Rooms"] = roomNames;
    j["RoomIds"] = roomIds; 
    return buildBuffer(106, j);
}

/*
Function: serializeResponse (GetPlayersInRoom)
Description: Converts GetPlayersInRoomResponse struct to binary buffer
Input: const GetPlayersInRoomResponse& response
Output: std::vector<unsigned char>
*/
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetPlayersInRoomResponse& response)
{
    json j;
    j["status"] = response.status;
    j["PlayersInRoom"] = response.players;
    return buildBuffer(108, j);
}

/*
Function: serializeResponse (JoinRoom)
Description: Converts JoinRoomResponse struct to binary buffer
Input: const JoinRoomResponse& response
Output: std::vector<unsigned char>
*/
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const JoinRoomResponse& response)
{
    json j;
    j["status"] = response.status;
    return buildBuffer(107, j);
}

/*
Function: serializeResponse (CreateRoom)
Description: Converts CreateRoomResponse struct to binary buffer
Input: const CreateRoomResponse& response
Output: std::vector<unsigned char>
*/
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const CreateRoomResponse& response)
{
    json j;
    j["status"] = response.status;
    j["roomId"] = response.roomId;
    return buildBuffer(105, j);
}

/*
Function: serializeResponse (HighScores)
Description: Converts HighScoreResponse struct to binary buffer with scores
Input: const HighScoreResponse& response
Output: std::vector<unsigned char>
*/
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const HighScoreResponse& response)
{
    json j;
    j["status"] = response.status;
    j["HighScores"] = response.statistics;
    return buildBuffer(110, j);
}
/*
Function: serializeResponse (Login)
Description: Converts LoginResponse struct to binary buffer
Input: const LoginResponse& response
Output: std::vector<unsigned char>
*/
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LoginResponse& response)
{
    json j;
    j["status"] = response.status;
    return buildBuffer(101, j); 
}

/*
Function: serializeResponse (Signup)
Description: Converts SignupResponse struct to binary buffer
Input: const SignupResponse& response
Output: std::vector<unsigned char>
*/
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const SignupResponse& response)
{
    json j;
    j["status"] = response.status;
    return buildBuffer(102, j); 
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const PersonalStatsResponse& res)
{
    nlohmann::json j;
    j["status"] = res.status;
    j["statistics"] = res.statistics;
    return buildBuffer(109, j);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const CloseRoomResponse& response)
{
    json j;
    j["status"] = response.status;
    return buildBuffer(111, j);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const StartGameResponse& response)
{
    json j;
    j["status"] = response.status;
    return buildBuffer(112, j);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LeaveRoomResponse& response)
{
    json j;
    j["status"] = response.status;
    return buildBuffer(113, j);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetRoomStateResponse& response)
{
    json j;
    j["status"] = response.status;
    j["hasGameBegun"] = response.hasGameBegun;
    j["players"] = response.players;
    j["AnswerCount"] = response.answerCount;
    j["answerTimeOut"] = response.answerTimeout;
    return buildBuffer(114, j);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LeaveGameResponse& response)
{
    json j;
    j["status"] = response.status;
    return buildBuffer(115, j);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const SubmitAnswerResponse& response)
{
    json j;
    j["status"] = response.status;
    j["correctAnswerId"] = response.correctAnswerId;
    return buildBuffer(117, j);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetQuestionResponse& response)
{
    json j;
    j["status"] = response.status;
    j["question"] = response.question;
    json answersJson;
    for (const auto& pair : response.answers)
    {
        answersJson[std::to_string(pair.first)] = pair.second;
    }
    j["answers"] = answersJson;
    return buildBuffer(116, j);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetGameResultsResponse& response)
{
    json j;
    j["status"] = response.status;
    json resultsJson = json::array();
    for (const auto& player : response.results)
    {
        json playerJson;
        playerJson["username"] = player.username;
        playerJson["correctAnswerCount"] = player.correctAnswerCount;
        playerJson["wrongAnswerCount"] = player.wrongAnswerCount;
        playerJson["averageAnswerTime"] = player.averageAnswerTime;
        resultsJson.push_back(playerJson);
    }
    j["playerResults"] = resultsJson;
    return buildBuffer(118, j);
}