#include "rmc.h"
#include "stream.hpp"

// --- Request ---

Quazal::Protocol::RMC::Request::Request(std::vector<uint8_t> data)
{
    Stream stream(data);

    uint32_t size = stream.Read<uint32_t>();

    uint8_t protocolByte = stream.Read<uint8_t>();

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

Quazal::Protocol::RMC::Request::~Request()
{
}

std::vector<uint8_t> Quazal::Protocol::RMC::Request::ToBytes()
{
    Stream stream;

    if (m_protocolId < 0xFF)
    {
        stream.Write<uint8_t>(static_cast<uint8_t>(m_protocolId) | 0x80);
    }
    else
    {
        stream.Write<uint8_t>(0xFF);
        stream.Write<uint16_t>(m_protocolId);
    }

    stream.Write<uint32_t>(m_callId);
    stream.Write<uint32_t>(m_methodId);
    stream.WriteVector(m_payload);

    Stream resStream;
    
    const auto& dataBuffer = stream.GetData();
    resStream.Write<uint32_t>(static_cast<uint32_t>(dataBuffer.size()));
    resStream.WriteVector(dataBuffer);

    return resStream.GetData();
}

// --- ResponseData ---

Quazal::Protocol::RMC::ResponseData::ResponseData() 
    : m_callId(0), m_methodId(0) 
{
}

Quazal::Protocol::RMC::ResponseData::~ResponseData()
{
}

std::vector<uint8_t> Quazal::Protocol::RMC::ResponseData::ToBytes()
{
    Stream stream;

    stream.Write<uint32_t>(m_callId);
    stream.Write<uint32_t>(m_methodId | 0x8000); 
    stream.WriteVector(m_data);

    return stream.GetData();
}

// --- ResponseError ---

Quazal::Protocol::RMC::ResponseError::ResponseError() 
    : errorCode(0), callId(0) 
{
}

Quazal::Protocol::RMC::ResponseError::~ResponseError()
{
}

std::vector<uint8_t> Quazal::Protocol::RMC::ResponseError::ToBytes()
{
    Stream stream;

    stream.Write<uint32_t>(errorCode);
    stream.Write<uint32_t>(callId);

    return stream.GetData();
}