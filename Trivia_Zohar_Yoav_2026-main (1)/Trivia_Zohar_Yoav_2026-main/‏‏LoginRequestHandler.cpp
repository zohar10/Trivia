#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"

/*
Function: LoginRequestHandler Constructor
Description: Initializes the login handler with references to LoginManager and RequestHandlerFactory
Input: LoginManager& loginManager, RequestHandlerFactory& handlerFactory
Output: None
*/
LoginRequestHandler::LoginRequestHandler(LoginManager& loginManager, RequestHandlerFactory& handlerFactory)
    : _loginManager(loginManager), _handlerFactory(handlerFactory)
{
}

/*
Function: isRequestRelevant
Description: Checks if the received request is relevant to the login handler (Code 1 for Login, Code 2 for Signup)
Input: RequestInfo info
Output: bool (True if relevant)
*/
bool LoginRequestHandler::isRequestRelevant(RequestInfo info)
{
    return info.id == 1 || info.id == 2;
}

/*
Function: handleRequest
Description: Processes the login or signup request and returns the result
Input: RequestInfo info
Output: RequestResult
*/
RequestResult LoginRequestHandler::handleRequest(RequestInfo info)
{
    if (info.id == 1)
    {
        return login(info);
    }
    return signup(info);
}

/*
Function: login
Description: Handles the login deserialization and logic via LoginManager and checks its return status
Input: RequestInfo info
Output: RequestResult
*/
RequestResult LoginRequestHandler::login(RequestInfo info)
{
    LoginRequest req = JsonRequestPacketDeserializer::deserializeLoginRequest(info.buffer);
    RequestResult res;

    int status = _loginManager.login(req.username, req.password);

    if (status == 1)
    {
        LoginResponse loginRes = { 1 };
        res.response = JsonResponsePacketSerializer::serializeResponse(loginRes);
        res.newHandler = (IRequestHandler*)_handlerFactory.createMenuRequestHandler(LoggedUser(req.username));
    }
    else
    {
        LoginResponse loginRes = { 0 };
        res.response = JsonResponsePacketSerializer::serializeResponse(loginRes);
        res.newHandler = this;
    }
    return res;
}

/*
Function: signup
Description: Handles the signup deserialization and logic via LoginManager and checks its return status
Input: RequestInfo info
Output: RequestResult
*/
RequestResult LoginRequestHandler::signup(RequestInfo info)
{
    SignupRequest req = JsonRequestPacketDeserializer::deserializeSignupRequest(info.buffer);
    RequestResult res;
    int status = _loginManager.signup(req.username, req.password, req.email);
    if (status == 1)
    {
        SignupResponse signupRes = { 1 };
        res.response = JsonResponsePacketSerializer::serializeResponse(signupRes);
        res.newHandler = this; 
    }
    else
    {
        SignupResponse signupRes = { 0 };
        res.response = JsonResponsePacketSerializer::serializeResponse(signupRes);
        res.newHandler = this;
    }
    return res;
}