#ifndef JSON_RESPONSE_PACKET_SERIALIZER_H
#define JSON_RESPONSE_PACKET_SERIALIZER_H

#include <vector>
#include <string>
#include <winsock2.h> 
#include "json.hpp"
#include "Room.h"

using json = nlohmann::json;

struct LoginResponse 
{ unsigned int status; 
};

struct SignupResponse 
{ unsigned int status;
};

struct LogoutResponse 
{ unsigned int status; 
};

struct JoinRoomResponse 
{ unsigned int status; 
};

struct CreateRoomResponse
{ unsigned int status;
    unsigned int roomId;
};

struct GetRoomsResponse {
    unsigned int status;
    std::vector<RoomData> rooms;
};

struct GetPlayersInRoomResponse {
    unsigned int status;
    std::vector<std::string> players;
};
struct PersonalStatsResponse {
    unsigned int status;
    std::vector<std::string> statistics; 
};
struct HighScoreResponse {
    unsigned int status;
    std::vector<std::string> statistics;
};

struct ErrorResponse {
    std::string message;
};
struct CloseRoomResponse { unsigned int status; };
struct StartGameResponse { unsigned int status; };
struct LeaveRoomResponse { unsigned int status; };
struct GetRoomStateResponse {
    unsigned int status;
    bool hasGameBegun;
    std::vector<std::string> players;
    unsigned int answerCount;
    unsigned int answerTimeout;
};
struct PlayerResults
{
    std::string username;
    unsigned int correctAnswerCount;
    unsigned int wrongAnswerCount;
    double averageAnswerTime;
};

struct GetGameResultsResponse
{
    unsigned int status;
    std::vector<PlayerResults> results;
};

struct GetQuestionResponse
{
    unsigned int status;
    std::string question;
    std::map<unsigned int, std::string> answers;
};

struct SubmitAnswerResponse
{
    unsigned int status;
    unsigned int correctAnswerId;
};

struct LeaveGameResponse
{
    unsigned int status;
};

class JsonResponsePacketSerializer {
public:
    static std::vector<unsigned char> serializeResponse(const LoginResponse& response);
    static std::vector<unsigned char> serializeResponse(const SignupResponse& response);
    static std::vector<unsigned char> serializeResponse(const ErrorResponse& response);
    static std::vector<unsigned char> serializeResponse(const LogoutResponse& response);
    static std::vector<unsigned char> serializeResponse(const GetRoomsResponse& response);
    static std::vector<unsigned char> serializeResponse(const GetPlayersInRoomResponse& response);
    static std::vector<unsigned char> serializeResponse(const JoinRoomResponse& response);
    static std::vector<unsigned char> serializeResponse(const CreateRoomResponse& response);
    static std::vector<unsigned char> serializeResponse(const HighScoreResponse& response);
    static std::vector<unsigned char> serializeResponse(const PersonalStatsResponse& res);
    static std::vector<unsigned char> serializeResponse(const CloseRoomResponse& response);
    static std::vector<unsigned char> serializeResponse(const StartGameResponse& response);
    static std::vector<unsigned char> serializeResponse(const LeaveRoomResponse& response);
    static std::vector<unsigned char> serializeResponse(const GetRoomStateResponse& response);
    static std::vector<unsigned char> serializeResponse(const GetGameResultsResponse& response);
    static std::vector<unsigned char> serializeResponse(const GetQuestionResponse& response);
    static std::vector<unsigned char> serializeResponse(const SubmitAnswerResponse& response);
    static std::vector<unsigned char> serializeResponse(const LeaveGameResponse& response);

private:
    static std::vector<unsigned char> buildBuffer(int code, json j);
};

#endif