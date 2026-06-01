#pragma once

#include "quazal/protocol/virtualport.h"
#include "quazal/protocol/typeflags.h"

#include <cstdint>
#include <vector>

namespace Quazal::Protocol
{
    class QPacket
    {
    public:
        QPacket(const std::vector<uint8_t>& data);
        ~QPacket();

        VirtualPort m_sourceVPort;
        VirtualPort m_destinationVPort;
        QPacketTypeFlags m_packetTypeFlags;
        uint8_t m_sessionId;
        uint32_t m_signature;
        uint16_t m_sequenceId;
        uint8_t m_fragmentId;
        uint32_t m_connSignature;
        uint16_t m_payloadSize;
        std::vector<uint8_t> m_payload;
        uint8_t m_checksum;
        bool m_useCompression;
        
        std::vector<uint8_t> Serialize() const;
    };
}