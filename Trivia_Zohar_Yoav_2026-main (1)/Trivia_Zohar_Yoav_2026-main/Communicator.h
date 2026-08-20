#ifndef COMMUNICATOR_H
#define COMMUNICATOR_H

#include <WinSock2.h>
#include <Windows.h>
#include <iostream>
#include <map>
#include <thread>
#include <vector>
#include "IRequestHandler.h"
#include "RequestHandlerFactory.h"

#pragma comment(lib, "ws2_32.lib")

class Communicator {
public:
    Communicator(RequestHandlerFactory& handlerFactory);
    ~Communicator() = default;

    void startHandleRequests();

private:
    SOCKET _serverSocket;
    RequestHandlerFactory& _handlerFactory;
    std::map<SOCKET, IRequestHandler*> _clients;

    void bindAndListen();
    void handleRequests();
    void handleNewClient(SOCKET clientSocket);
};

#endif