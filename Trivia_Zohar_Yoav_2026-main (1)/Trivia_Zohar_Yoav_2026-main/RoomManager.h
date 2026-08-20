#pragma once
#include "Room.h"
#include <map>
#include <vector>
class RoomManager 
{
public:
    void createRoom(LoggedUser user, RoomData data);
    void deleteRoom(unsigned int ID);
    unsigned int getRoomState(unsigned int ID);
    std::vector<RoomData> getRooms() const;
    Room& getRoom(unsigned int roomId);
    std::vector<RoomData> getAvailableRooms() const;
    unsigned int getNextRoomId();
private:
    std::map<unsigned int, Room> _rooms;
    unsigned int _nextRoomId = 1;
};