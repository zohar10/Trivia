#include "LoginManager.h"
#include <iostream>
#include <algorithm>

/*
Function: LoginManager Constructor
Description: Initializes the login manager with a reference to the database interface
Input: IDatabase& database
Output: None
*/
LoginManager::LoginManager(IDatabase& database) : _database(database)
{
}

/*
Function: signup
Description: Registers a new user into the database if the username does not exist
Input: const std::string& username, const std::string& password, const std::string& email
Output: int (1 for success, 0 for failure)
*/
int LoginManager::signup(const std::string& username, const std::string& password, const std::string& email)
{
    if (_database.doesUserExist(username))
    {
        std::cerr << "Signup failed: User already exists" << std::endl;
        return 0;
    }

    _database.addNewUser(username, password, email);
    std::cout << "User registered successfully!" << std::endl;
    return 1;
}

/*
Function: login
Description: Validates user credentials against the DB and logs the user in if valid
Input: const std::string& username, const std::string& password
Output: int (1 for success, 0 for failure)
*/
int LoginManager::login(const std::string& username, const std::string& password)
{
    if (isUserLoggedIn(username))
    {
        std::cerr << "Login failed: User is already logged in" << std::endl;
        return 0;
    }
    if (!_database.doesUserExist(username))
    {
        std::cerr << "Login failed: User does not exist" << std::endl;
        return 0;
    }
    if (!_database.doesPasswordMatch(username, password))
    {
        std::cerr << "Login failed: Incorrect password" << std::endl;
        return 0;
    }

    _loggedUsers.emplace_back(username);
    std::cout << "User logged in successfully!" << std::endl;
    return 1;
}

/*
Function: logout
Description: Removes a user from the vector of currently logged-in users using a simple loop
Input: const std::string& username
Output: None
*/
void LoginManager::logout(const std::string& username)
{
    for (auto it = _loggedUsers.begin(); it != _loggedUsers.end(); ++it)
    {
        if (it->getUsername() == username)
        {
            _loggedUsers.erase(it);
            std::cout << "User logged out successfully." << std::endl;
            return;
        }
    }
    std::cerr << "Logout failed: User is not logged in" << std::endl;
}

/*
Function: getLoggedUsers
Description: Returns a read-only reference to the list of currently logged-in users
Input: None
Output: const std::vector<LoggedUser>&
*/
const std::vector<LoggedUser>& LoginManager::getLoggedUsers() const
{
    return _loggedUsers;
}

/*
Function: isUserLoggedIn
Description: Helper function that checks if a specific user is currently logged in
Input: const std::string& username
Output: bool (True if logged in)
*/
bool LoginManager::isUserLoggedIn(const std::string& username) const
{
    for (const auto& user : _loggedUsers)
    {
        if (user.getUsername() == username)
        {
            return true;
        }
    }
    return false;
}