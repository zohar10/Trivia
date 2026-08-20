#include "Communicator.h"
#include "LoginRequestHandler.h"
#include <iostream>

/*
Function: Communicator Constructor
Description: Initializes the communicator with the factory and sets up the server socket
Input: RequestHandlerFactory& handlerFactory
Output: None
*/
Communicator::Communicator(RequestHandlerFactory& handlerFactory)
    : _handlerFactory(handlerFactory), _serverSocket(INVALID_SOCKET) 
{
}

/*
Function: startHandleRequests
Description: Binds the socket and starts the thread that listens for new clients
Input: None
Output: None
*/
void Communicator::startHandleRequests() 
{
    bindAndListen();
    std::thread acceptThread(&Communicator::handleRequests, this);
    acceptThread.detach();
}

/*
Function: bindAndListen
Description: Sets up the server socket, binds it to port 8200, and starts listening
Input: None
Output: None
*/
void Communicator::bindAndListen() 
{
    _serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (_serverSocket == INVALID_SOCKET) 
    {
        std::cerr << "Error creating server socket" << std::endl;
        return;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8200);

    if (bind(_serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) 
    {
        std::cerr << "Bind failed" << std::endl;
        return;
    }

    if (listen(_serverSocket, SOMAXCONN) == SOCKET_ERROR) 
    {
        std::cerr << "Listen failed" << std::endl;
        return;
    }
    std::cout << "Server is listening on port 8200..." << std::endl;
}

/*
Function: handleRequests
Description: The main loop that accepts new client connections
Input: None
Output: None
*/
void Communicator::handleRequests() 
{
    while (true) 
    {
        SOCKET clientSocket = accept(_serverSocket, NULL, NULL);
        if (clientSocket == INVALID_SOCKET) {
            std::cerr << "Accept failed" << std::endl;
            continue;
        }
        std::cout << "New client connected!" << std::endl;
        _clients[clientSocket] = _handlerFactory.createLoginRequestHandler();
        std::thread clientThread(&Communicator::handleNewClient, this, clientSocket);
        clientThread.detach();
    }
}

/*
Function: handleNewClient
Description: Handles communication with a specific client, routes requests, and updates state
Input: SOCKET clientSocket
Output: None
*/
void Communicator::handleNewClient(SOCKET clientSocket) 
{
    while (true) 
    {
        char codeBuffer[1];
        int res = recv(clientSocket, codeBuffer, 1, 0);
        if (res <= 0) 
            break;
        int requestId = static_cast<int>(codeBuffer[0]);
        std::cout << "DEBUG: Received request code: " << requestId << std::endl;
        char lengthBuffer[4];
        res = recv(clientSocket, lengthBuffer, 4, 0);
        if (res <= 0)
            break;
        unsigned int dataLength = 0;
        memcpy(&dataLength, lengthBuffer, 4);
        dataLength = ntohl(dataLength);
        std::vector<unsigned char> payload(dataLength);
        if (dataLength > 0)
        {
            res = recv(clientSocket, reinterpret_cast<char*>(payload.data()), dataLength, 0);
            if (res <= 0)
                break;
        }
        try {
            RequestInfo info;
            info.id = requestId;
            info.buffer = payload;
            info.receptionTime = std::time(nullptr);
            IRequestHandler* currentHandler = _clients[clientSocket];
            if (currentHandler && currentHandler->isRequestRelevant(info))
            {
                RequestResult result = currentHandler->handleRequest(info);
                send(clientSocket, reinterpret_cast<const char*>(result.response.data()), static_cast<int>(result.response.size()), 0);
                if (result.newHandler != nullptr && result.newHandler != currentHandler)
                {
                    delete currentHandler;
                    _clients[clientSocket] = result.newHandler;
                }
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Exception occurred while handling request: " << e.what() << std::endl;
            break; 
        }
        catch (...) {
            std::cerr << "UNKNOWN EXCEPTION in handleRequest!" << std::endl;
            break;
        }
        }
    std::cout << "Client disconnected." << std::endl;
    if (_clients[clientSocket] != nullptr) 
    {
        delete _clients[clientSocket];
    }
    _clients.erase(clientSocket);
    closesocket(clientSocket);
}