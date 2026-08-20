#ifndef LOGINMANAGER_H
#define LOGINMANAGER_H

#include "IDatabase.h"
#include "LoggedUser.h"
#include <vector>
#include <string>

class LoginManager
{
public:
    LoginManager(IDatabase& database);
    ~LoginManager() = default;
    int signup(const std::string& username, const std::string& password, const std::string& email);
    int login(const std::string& username, const std::string& password);
    void logout(const std::string& username);

    const std::vector<LoggedUser>& getLoggedUsers() const;

private:
    IDatabase& _database;
    std::vector<LoggedUser> _loggedUsers;

    bool isUserLoggedIn(const std::string& username) const;
};

#endif