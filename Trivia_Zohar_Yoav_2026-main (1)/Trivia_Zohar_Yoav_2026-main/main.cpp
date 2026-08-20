#include "SqliteDataBase.h"
#include "RequestHandlerFactory.h"
#include "Communicator.h"
#include <iostream>

int main() 
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) 
    {
        std::cerr << "WSAStartup failed" << std::endl;
        return 1;
    }
    try 
    {
        SqliteDataBase db;
        RequestHandlerFactory factory(db);
        Communicator communicator(factory);
        std::cout << "--- Starting Trivia Server Version 1.0.3 ---" << std::endl;
        communicator.startHandleRequests();
        std::string input;
        while (input != "EXIT")
        {
            std::cin >> input;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Critical error: " << e.what() << std::endl;
    }
    WSACleanup();
    return 0;
}