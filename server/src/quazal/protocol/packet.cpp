#include "packet.h"

#include "stream.hpp"

#include "quazal/util/rc4.h"
#include "quazal/util/zlib.h"

#include "quazal/protocol/checksum.h"

#include <stdexcept>
#include <sstream>
#include <iomanip>

Quazal::Protocol::QPacket::QPacket(const std::vector<uint8_t> &data) // Лучше передавать по константной ссылке
{
    if (data.size() < 10)
    {
        throw std::runtime_error("Data too short for valid packet");
    }

    size_t packetLen = data.size();
    uint8_t expectedChecksum = data[packetLen - 1];

    // Validating checksum
    uint8_t calculatedChecksum = Quazal::Protocol::MakeChecksum(data.data(), packetLen - 1);
    if (calculatedChecksum != expectedChecksum)
    {
        throw std::runtime_error("Invalid checksum");
    }

    Stream stream(data);

    m_sourceVPort = VirtualPort::FromByte(stream.Read<uint8_t>());
    m_destinationVPort = VirtualPort::FromByte(stream.Read<uint8_t>());

    m_packetTypeFlags = QPacketTypeFlags::FromU8(stream.Read<uint8_t>());

    m_sessionId = stream.Read<uint8_t>();
    m_signature = stream.Read<uint32_t>();
    m_sequenceId = stream.Read<uint16_t>();

    m_connSignature = 0;
    m_fragmentId = 0;

    if (m_packetTypeFlags.packetType == QPacketType::SYN || m_packetTypeFlags.packetType == QPacketType::CONNECT)
        m_connSignature = stream.Read<uint32_t>();

    if (m_packetTypeFlags.packetType == QPacketType::DATA)
        m_fragmentId = stream.Read<uint8_t>();

    size_t remainingBytes = stream.Remaining();

    if (m_packetTypeFlags.HasSize())
    {
        m_payloadSize = stream.Read<uint16_t>();
    }
    else
    {
        if (remainingBytes < 1)
        {
            throw std::runtime_error("Missing payload/checksum");
        }
        m_payloadSize = remainingBytes - 1; // -1 for checksum
    }

    std::vector<uint8_t> rawPayload = stream.ReadBytes(m_payloadSize);

    if (m_destinationVPort.type == StreamType::RVSecure)
    {
        std::vector<uint8_t> decryptedPayload =
            Quazal::Util::RC4_Decrypt(rawPayload, "CD&ML");

        if (!decryptedPayload.empty())
        {
            uint8_t compressionRatio = decryptedPayload[0];
            m_useCompression = (compressionRatio != 0);

            decryptedPayload.erase(decryptedPayload.begin());

            if (m_useCompression)
            {
                m_payload = Quazal::Util::Zlib::DecompressAuto(decryptedPayload);
            }
            else
            {
                m_payload = std::move(decryptedPayload);
            }
        }
        else
        {
            m_useCompression = false;
            m_payload = std::move(decryptedPayload);
        }
    }
    else
    {
        // TODO other stream types
        m_useCompression = false;
        m_payload = std::move(rawPayload);
    }

    m_checksum = stream.Read<uint8_t>();
}

Quazal::Protocol::QPacket::~QPacket()
{
}

std::vector<uint8_t> Quazal::Protocol::QPacket::Serialize() const
{
    Stream stream;

    stream.Write<uint8_t>(m_sourceVPort.ToByte());
    stream.Write<uint8_t>(m_destinationVPort.ToByte());

    stream.Write<uint8_t>(m_packetTypeFlags.ToU8());

    stream.Write<uint8_t>(m_sessionId);

    stream.Write<uint32_t>(m_signature);
    stream.Write<uint16_t>(m_sequenceId);

    if (m_packetTypeFlags.packetType == QPacketType::SYN || m_packetTypeFlags.packetType == QPacketType::CONNECT)
    {
        stream.Write<uint32_t>(m_connSignature);
    }
    else if (m_packetTypeFlags.packetType == QPacketType::DATA)
    {
        stream.Write<uint8_t>(m_fragmentId);
    }

    std::vector<uint8_t> payload;

    if (m_payload.empty())
    {

    }
    else if (m_destinationVPort.type == StreamType::RVSecure)
    {
        if (m_useCompression)
        {
            std::vector<uint8_t> compressed = Quazal::Util::Zlib::Compress(m_payload, 6);

            payload.reserve(1 + compressed.size());
            payload.push_back(1);
            payload.insert(payload.end(), compressed.begin(), compressed.end());
        }
        else
        {
            payload.reserve(1 + m_payload.size());
            payload.push_back(0);
            payload.insert(payload.end(), m_payload.begin(), m_payload.end());
        }
    }
    else
    {
        payload = m_payload;
    }

    if (m_destinationVPort.type == StreamType::RVSecure && m_packetTypeFlags.packetType != QPacketType::SYN)
    {
        payload = Quazal::Util::RC4_Encrypt(payload, "CD&ML");
    }

    if (m_packetTypeFlags.HasSize())
    {
        stream.Write<uint16_t>(static_cast<uint16_t>(payload.size()));
    }

    stream.WriteVector(payload);

    const auto &buffer = stream.GetData();
    uint8_t checksum = Quazal::Protocol::MakeChecksum(buffer.data(), buffer.size());
    stream.Write<uint8_t>(checksum);

    return stream.GetData();
}