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

        Request(std::vector<uint8_t> data);
        ~Request();

        std::vector<uint8_t> ToBytes();
    };

    class ResponseData
    {
    public:
        uint32_t m_callId;
        uint32_t m_methodId; // In response OR with 0x8000 (methodId | 0x8000)
        std::vector<uint8_t> m_data;
        
        ResponseData();
        ~ResponseData();

        std::vector<uint8_t> ToBytes();
    };

    class ResponseError
    {
    public:
        uint32_t errorCode;
        uint32_t callId;

        ResponseError();
        ~ResponseError();

        std::vector<uint8_t> ToBytes();
    };
}