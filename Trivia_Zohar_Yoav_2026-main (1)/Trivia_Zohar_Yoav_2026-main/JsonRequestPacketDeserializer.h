#ifndef JSON_REQUEST_PACKET_DESERIALIZER_H
#define JSON_REQUEST_PACKET_DESERIALIZER_H

#include <vector>
#include <string>

struct LoginRequest {
    std::string username;
    std::string password;
};

struct SignupRequest {
    std::string username;
    std::string password;
    std::string email;
};
struct GetPlayersInRoomRequest {
    unsigned int roomId;
};

struct JoinRoomRequest {
    unsigned int roomId;
};

struct CreateRoomRequest {
    std::string roomName;
    unsigned int maxUsers;
    unsigned int questionCount;
    unsigned int answerTimeout;
};
struct SubmitAnswerRequest
{
    unsigned int answerId;
};

class JsonRequestPacketDeserializer 
{
public:
    static LoginRequest deserializeLoginRequest(const std::vector<unsigned char>& buffer);
    static SignupRequest deserializeSignupRequest(const std::vector<unsigned char>& buffer);
    static GetPlayersInRoomRequest deserializeGetPlayersInRoomRequest(const std::vector<unsigned char>& buffer);
    static JoinRoomRequest deserializeJoinRoomRequest(const std::vector<unsigned char>& buffer);
    static CreateRoomRequest deserializeCreateRoomRequest(const std::vector<unsigned char>& buffer);
    static SubmitAnswerRequest deserializeSubmitAnswerRequest(const std::vector<unsigned char>& buffer);

};

#endif