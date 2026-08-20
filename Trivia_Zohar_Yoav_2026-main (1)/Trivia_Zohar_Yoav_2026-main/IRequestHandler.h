#ifndef IREQUEST_HANDLER_H
#define IREQUEST_HANDLER_H

#include <vector>
#include <ctime>

struct RequestInfo;
struct RequestResult;

class IRequestHandler 
{
public:
    virtual ~IRequestHandler() = default;
    virtual bool isRequestRelevant(RequestInfo info) = 0;
    virtual RequestResult handleRequest(RequestInfo info) = 0;
};

struct RequestInfo {
    int id;              
    std::time_t receptionTime;
    std::vector<unsigned char> buffer; 
};

struct RequestResult {
    std::vector<unsigned char> response; 
    IRequestHandler* newHandler;         
};

#endif