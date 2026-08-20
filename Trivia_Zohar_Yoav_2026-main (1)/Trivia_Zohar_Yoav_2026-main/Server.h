#ifndef SERVER_H
#define SERVER_H

#include "Communicator.h"

class Server 
{
public:
    void run();

private:
    Communicator m_communicator;
};

#endif