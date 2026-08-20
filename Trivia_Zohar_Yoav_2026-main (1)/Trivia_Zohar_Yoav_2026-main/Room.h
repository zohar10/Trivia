#pragma once

#include <string>
#include <vector>
#include "LoggedUser.h" 

struct RoomData
{
    unsigned int id;
    std::string name;
    unsigned int maxPlayers;
    unsigned int numOfQuestionsInGame;
    unsigned int timePerQuestion;
    unsigned int isActive;
};

class Room
{
public:
    Room();
    Room(RoomData data);
    void addUser(LoggedUser user);
    void removeUser(LoggedUser user);
    std::vector<std::string> getAllUsers() const;
    RoomData getRoomData() const;
    bool getHasGameBegun() const { return _hasGameBegun; }
    void setGameBegun() { _hasGameBegun = true; }
    void setClosed() { _metadata.isActive = 0; }
private:
    RoomData _metadata;
    std::vector<LoggedUser> _users;
    bool _hasGameBegun = false;
};