/*#include "connection.h"

namespace Quazal
{
    Connection* ConnectionManager::GetConnection(uint32_t id)
    {
        auto it = m_connections.find(id);
        if (it != m_connections.end())
            return &it->second;
        return nullptr;
    }

    void ConnectionManager::AddConnection(const sockaddr_in& address)
    {
        ConnectionID id = m_nextConnectionId++;

        m_connections[id] = {
            .address = address,
            .recvId = id,
            .sendId = 0,
            .seqId = 0,
            .serverSeqId = 0,
            .client = { .pid = 0 }
        };
    }

    void ConnectionManager::RemoveConnection(const sockaddr_in& address)
    {
        ConnectionID id = address.sin_addr.s_addr ^ address.sin_port;
        m_connections.erase(id);
    }
}*/