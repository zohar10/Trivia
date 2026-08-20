#include "LoggedUser.h"

/*
Function: LoggedUser Constructor
Description: Initializes a new logged-in user object with their username
Input: const std::string& username
Output: None
*/
LoggedUser::LoggedUser(const std::string& name) : _username(name)
{

}

/*
Function: getUsername
Description: Returns the username of the logged-in user
Input: None
Output: std::string
*/
std::string LoggedUser::getUsername() const 
{
    return _username;
}

bool LoggedUser::operator<(const LoggedUser& other) const
{
    return _username < other._username;
}