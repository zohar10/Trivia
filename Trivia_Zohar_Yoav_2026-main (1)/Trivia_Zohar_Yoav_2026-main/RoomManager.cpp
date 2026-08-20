    #include "RoomManager.h"

    /*
     * Creates a new room and adds it to the managed rooms map
     * input: LoggedUser user (creator), RoomData data
     * output: none
     */
    void RoomManager::createRoom(LoggedUser user, RoomData data) 
    {
        Room newRoom(data);
        newRoom.addUser(user);
        _rooms[data.id] = newRoom;
    }
    /*
     * Removes a room from the manager by its ID
     * input: unsigned int ID
     * output: none
     */
    void RoomManager::deleteRoom(unsigned int ID) 
    {
        _rooms.erase(ID);
    }
    /*
     * Returns the activity status of a specific room
     * input: unsigned int ID
     * output: unsigned int (status code)
     */
    unsigned int RoomManager::getRoomState(unsigned int ID) 
    {
        if (_rooms.find(ID) != _rooms.end()) 
        {
            return _rooms[ID].getRoomData().isActive;
        }
        return 0;
    }

    /*
     * Returns a list of all rooms currently managed
     * input: none
     * output: std::vector<RoomData>
     */
    std::vector<RoomData> RoomManager::getRooms() const
    {
        std::vector<RoomData> allRooms;
        for (const auto& roomPair : _rooms)
        {
            allRooms.push_back(roomPair.second.getRoomData());
        }
        return allRooms;
    }

    Room& RoomManager::getRoom(unsigned int roomId)
    {
        return _rooms[roomId];
    }
    std::vector<RoomData> RoomManager::getAvailableRooms() const
    {
        std::vector<RoomData> availableRooms;
        for (const auto& pair : _rooms)
        {
            if (pair.second.getRoomData().isActive == 1 && !pair.second.getHasGameBegun())
            {
                availableRooms.push_back(pair.second.getRoomData());
            }
        }
        return availableRooms;
    }
    unsigned int RoomManager::getNextRoomId() {
        return _nextRoomId++;
    }