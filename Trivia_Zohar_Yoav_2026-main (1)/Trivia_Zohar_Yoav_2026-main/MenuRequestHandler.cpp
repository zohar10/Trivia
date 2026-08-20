    #include "MenuRequestHandler.h"
    #include "JsonResponsePacketSerializer.h"
    #include "JsonRequestPacketDeserializer.h"
    #include "RequestHandlerFactory.h"
    #include "Room.h"
    #include <iostream>

    /*
    Function: MenuRequestHandler (Constructor)
    Description: Initializes the handler with the current user, managers, and factory.
    Input: const LoggedUser& user, RoomManager& roomManager, StatisticsManager& statsManager, RequestHandlerFactory& factory
    Output: None
    */
    MenuRequestHandler::MenuRequestHandler(const LoggedUser& user, RoomManager& roomManager, StatisticsManager& statsManager, RequestHandlerFactory& factory)
        : _user(user), _roomManager(roomManager), _statisticsManager(statsManager), _handlerFactory(factory)
    {
    }

    /*
    Function: isRequestRelevant
    Description: Checks if the incoming request ID is valid for the menu state (Codes 101, 105-110).
    Input: RequestInfo info
    Output: bool
    */
    bool MenuRequestHandler::isRequestRelevant(RequestInfo info)
    {
        return info.id == 101 || (info.id >= 105 && info.id <= 110);
    }

    /*
    Function: handleRequest
    Description: Routes the request to the appropriate internal handler function based on the ID.
    Input: RequestInfo info
    Output: RequestResult
    */
    RequestResult MenuRequestHandler::handleRequest(RequestInfo info)
    {
        if (!isRequestRelevant(info))
        {
            return { JsonResponsePacketSerializer::serializeResponse(ErrorResponse{"Invalid Request"}), nullptr };
        }

        switch (info.id)
        {
        case 101: return logout(info);
        case 105: return createRoom(info);
        case 106: return getRooms(info);
        case 107: return joinRoom(info);
        case 108: return getPlayersInRoom(info);
        case 109: return getPersonalStats(info);
        case 110: return getHighScores(info);
        default:
            return { JsonResponsePacketSerializer::serializeResponse(ErrorResponse{"Unknown Request"}), nullptr };
        }
    }

    /*
    Function: logout
    Description: Handles user logout, updates the LoginManager and transitions back to LoginRequestHandler.
    Input: RequestInfo info
    Output: RequestResult
    */
    RequestResult MenuRequestHandler::logout(RequestInfo info)
    {
        _handlerFactory.getLoginManager().logout(_user.getUsername());
        LogoutResponse res{ 1 };
        return { JsonResponsePacketSerializer::serializeResponse(res), (IRequestHandler*)_handlerFactory.createLoginRequestHandler() };
    }

    /*
    Function: getRooms
    Description: Fetches the list of all existing rooms from the RoomManager and serializes them.
    Input: RequestInfo info
    Output: RequestResult
    */
    RequestResult MenuRequestHandler::getRooms(RequestInfo info)
    {
        GetRoomsResponse res;
        res.status = 1;
        res.rooms = _roomManager.getAvailableRooms(); 
        return { JsonResponsePacketSerializer::serializeResponse(res), nullptr };
    }

    /*
    Function: getHighScores
    Description: Retrieves the top 5 scores from the StatisticsManager and returns them to the client.
    Input: RequestInfo info
    Output: RequestResult
    */
    RequestResult MenuRequestHandler::getHighScores(RequestInfo info)
    {
        HighScoreResponse res;
        res.status = 1;
        res.statistics = _statisticsManager.getHighScore();
        return { JsonResponsePacketSerializer::serializeResponse(res), nullptr };
    }

    /*
    Function: createRoom
    Description: Parses room creation details and updates the RoomManager.
    Input: RequestInfo info
    Output: RequestResult
    */
    RequestResult MenuRequestHandler::createRoom(RequestInfo info)
    {
        CreateRoomRequest req = JsonRequestPacketDeserializer::deserializeCreateRoomRequest(info.buffer);
        RoomData data;
        data.id = _roomManager.getNextRoomId();
        data.name = req.roomName;
        data.maxPlayers = req.maxUsers;
        data.numOfQuestionsInGame = req.questionCount;
        data.timePerQuestion = req.answerTimeout;
        data.isActive = 1;
        _roomManager.createRoom(_user, data);

        CreateRoomResponse res{ 1, data.id };
        return { JsonResponsePacketSerializer::serializeResponse(res),
                 (IRequestHandler*)_handlerFactory.createRoomAdminRequestHandler(_user, _roomManager.getRoom(data.id)) };
    }

    /*
    Function: joinRoom
    Description: Processes a request to join a specific room.
    Input: RequestInfo info
    Output: RequestResult
    */
    RequestResult MenuRequestHandler::joinRoom(RequestInfo info)
    {
        JoinRoomRequest req = JsonRequestPacketDeserializer::deserializeJoinRoomRequest(info.buffer);
        JoinRoomResponse res;

        try
        {
            _roomManager.getRoom(req.roomId).addUser(_user);
            res.status = 1; 
            return { JsonResponsePacketSerializer::serializeResponse(res),
                     (IRequestHandler*)_handlerFactory.createRoomMemberRequestHandler(_user, _roomManager.getRoom(req.roomId)) };
        }
        catch (...)
        {
            res.status = 0;
            return { JsonResponsePacketSerializer::serializeResponse(res), nullptr };
        }
    }

    /*
    Function: getPlayersInRoom
    Description: Retrieves and returns the list of players currently in a specific room.
    Input: RequestInfo info
    Output: RequestResult
    */
    RequestResult MenuRequestHandler::getPlayersInRoom(RequestInfo info)
    {
        GetPlayersInRoomRequest req = JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(info.buffer);
        GetPlayersInRoomResponse res;
        res.status = 1;
        res.players = _roomManager.getRoom(req.roomId).getAllUsers();
        return { JsonResponsePacketSerializer::serializeResponse(res), nullptr };
    }
    RequestResult MenuRequestHandler::getPersonalStats(RequestInfo info)
    {
        std::cout << "DEBUG: Handling personal stats request for user: " << _user.getUsername() << std::endl;
        std::vector<std::string> stats = _statisticsManager.getUserStatistics(_user.getUsername());

        std::cout << "DEBUG: Sending stats to client. List size: " << stats.size() << std::endl;
        for (const auto& line : stats) {
            std::cout << "DEBUG: Stat line: " << line << std::endl;
        }

        PersonalStatsResponse res;
        res.status = 1;
        res.statistics = stats;
        return { JsonResponsePacketSerializer::serializeResponse(res), nullptr };
    }