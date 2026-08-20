#ifndef LOGIN_REQUEST_HANDLER_H
#define LOGIN_REQUEST_HANDLER_H

#include "IRequestHandler.h"
#include "LoginManager.h"
class RequestHandlerFactory;

class LoginRequestHandler : public IRequestHandler
{
public:
    LoginRequestHandler(LoginManager& loginManager, RequestHandlerFactory& handlerFactory);
    virtual ~LoginRequestHandler() = default;

    bool isRequestRelevant(RequestInfo info) override;
    RequestResult handleRequest(RequestInfo info) override;

private:
    LoginManager& _loginManager;
    RequestHandlerFactory& _handlerFactory;

    RequestResult login(RequestInfo info);
    RequestResult signup(RequestInfo info);
};

#endif