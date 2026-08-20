#ifndef LOGGED_USER_H
#define LOGGED_USER_H

#include <string>

class LoggedUser {
public:
    LoggedUser(const std::string& name);
    std::string getUsername() const;
    bool operator==(const LoggedUser& other) const;
    bool operator<(const LoggedUser& other) const;
private:
    std::string _username;
};

#endif