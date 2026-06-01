/*#pragma once

#include <WinSock2.h>
#include <cstdint>
#include <unordered_map>

namespace Quazal
{
    typedef uint32_t ConnectionID;

    struct Connection
    {
        sockaddr_in address;
        
        uint32_t recvId;
        uint32_t sendId;

        uint16_t seqId;
        uint16_t serverSeqId;

        QClient client;
    };

    struct QClient
    {
        uint32_t pid;
    };

    class ConnectionManager
    {
    public:
        Connection* GetConnection(uint32_t id);
        void AddConnection(const sockaddr_in& address);
        void RemoveConnection(const sockaddr_in& address);
    private:
        std::unordered_map<ConnectionID, Connection> m_connections;
        uint32_t m_nextConnectionId = 1;
    };
}
*/