#include "Room.h"
#include <algorithm>

/*
Function: Room Constructor
Description: Initializes a new room with given metadata
Input: RoomData data
Output: None
*/
Room::Room(RoomData data) : _metadata(data), _hasGameBegun(false)
{
}
Room::Room() : _hasGameBegun(false)
{
}
/*
Function: addUser
Description: Adds a user to the room if the maximum capacity has not been reached
Input: LoggedUser user
Output: None
*/
void Room::addUser(LoggedUser user)
{
    if (_users.size() < _metadata.maxPlayers)
    {
        _users.push_back(user);
    }
}
/*
Function: removeUser
Description: Finds and removes a specific user from the room's user list
Input: LoggedUser user
Output: None
*/
void Room::removeUser(LoggedUser user)
{
    for (auto it = _users.begin(); it != _users.end(); ++it)
    {
        if (*it == user)
        {
            _users.erase(it);
            break;
        }
    }
}
/*
Function: getAllUsers
Description: Retrieves a list of all usernames currently in the room
Input: None
Output: std::vector<std::string>
*/
std::vector<std::string> Room::getAllUsers() const
{
    std::vector<std::string> names;
    for (const auto& user : _users)
    {
        names.push_back(user.getUsername());
    }
    return names;
}
/*
Function: getRoomData
Description: Returns the room's metadata information
Input: None
Output: RoomData
*/
RoomData Room::getRoomData() const
{
    return _metadata;
}
/*
Function: operator==
Description: Compares two LoggedUser objects based on their username
Input: const LoggedUser& other
Output: bool (true if usernames match)
*/
bool LoggedUser::operator==(const LoggedUser& other) const
{
    return this->_username == other._username;
}