#include "JsonRequestPacketDeserializer.h"
#include "json.hpp"
#include <iostream>

using json = nlohmann::json;

/*
Function: getJsonFromBuffer
Description: Extracts the JSON part of the packet by skipping the message code (1 byte)
             and the length field (4 bytes), then parses it.
Input: const std::vector<unsigned char>& buffer
Output: nlohmann::json
*/
json getJsonFromBuffer(const std::vector<unsigned char>& buffer) {
    if (buffer.empty())
    {
        return json::object();
    }
    std::string jsonStr(buffer.begin(), buffer.end());
    json j = json::parse(jsonStr);
    std::cout << "DEBUG: Received JSON from client: " << j.dump() << std::endl;
    return j;
}
/*
Function: deserializeLoginRequest
Description: Parses a JSON buffer into a LoginRequest struct
*/
LoginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(const std::vector<unsigned char>& buffer)
{
    LoginRequest req;
    json j = getJsonFromBuffer(buffer);
    req.username = j.value("username", "");
    req.password = j.value("password", "");

    return req;
}

/*
Function: deserializeSignupRequest
Description: Parses a JSON buffer into a SignupRequest struct
*/
SignupRequest JsonRequestPacketDeserializer::deserializeSignupRequest(const std::vector<unsigned char>& buffer)
{
    SignupRequest req;
    json j = getJsonFromBuffer(buffer);
    req.username = j.value("username", "");
    req.password = j.value("password", "");
    req.email = j.value("email", "");

    return req;
}

/*
Function: deserializeGetPlayersInRoomRequest
Description: Parses roomId from buffer
*/
GetPlayersInRoomRequest JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(const std::vector<unsigned char>& buffer)
{
    GetPlayersInRoomRequest req;
    json j = getJsonFromBuffer(buffer);
    req.roomId = j.value("roomId", 0); 
    return req;
}

/*
Function: deserializeJoinRoomRequest
Description: Parses roomId from buffer
*/
JoinRoomRequest JsonRequestPacketDeserializer::deserializeJoinRoomRequest(const std::vector<unsigned char>& buffer)
{
    JoinRoomRequest req;
    json j = getJsonFromBuffer(buffer);
    req.roomId = j.value("roomId", 0);
    return req;
}

/*
Function: deserializeCreateRoomRequest
Description: Parses room details from buffer
*/
CreateRoomRequest JsonRequestPacketDeserializer::deserializeCreateRoomRequest(const std::vector<unsigned char>& buffer)
{
    CreateRoomRequest req;
    json j = getJsonFromBuffer(buffer);
    req.roomName = j.value("roomName", "Default Room");
    req.maxUsers = j.value("maxUsers", 4);
    req.questionCount = j.value("questionCount", 10);
    req.answerTimeout = j.value("answerTimeout", 5);
    return req;
}

SubmitAnswerRequest JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(const std::vector<unsigned char>& buffer)
{
    SubmitAnswerRequest req;
    json j = getJsonFromBuffer(buffer);
    req.answerId = j.value("answerId", 0);
    return req;
}