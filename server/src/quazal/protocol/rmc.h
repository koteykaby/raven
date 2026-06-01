#pragma once

#include <cstdint>
#include <vector>

namespace Quazal::Protocol::RMC
{
    class Request
    {
    public:
        uint16_t m_protocolId;
        uint32_t m_callId;
        uint32_t m_methodId;
        std::vector<uint8_t> m_payload;

        Request(std::vector<uint8_t>& data);
        ~Request();
    };
}