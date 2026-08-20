#include "Server.h"
#include <iostream>
#include <string>

/*
Function: run
Description: Starts the communicator in a separate thread and listens for console commands
Input: None
Output: None
*/
void Server::run() 
{
    std::thread communicatorThread(&Communicator::startHandleRequests, &m_communicator);
    communicatorThread.detach();

    std::string command;
    while (command != "EXIT") 
    {
        std::cin >> command;
    }
}