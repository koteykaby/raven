#include "rmc.h"

#include "stream.hpp"

Quazal::Protocol::RMC::Request::Request(std::vector<uint8_t> &data)
{
    Stream stream(data);

    uint32_t size = stream.Read<uint32_t>();

    uint8_t protocolByte = stream.Read<uint8_t>();

    bool isRequest = (protocolByte & 0x80) != 0;

    if (protocolByte == 0xFF)
    {
        m_protocolId = stream.Read<uint16_t>();
    }
    else
    {
        m_protocolId = static_cast<uint16_t>(protocolByte & ~0x80);
    }

    m_callId = stream.Read<uint32_t>();
    m_methodId = stream.Read<uint32_t>();

    m_payload = stream.ReadBytes(stream.Remaining());
}