#include "handler.h"

#include <stdexcept>
#include "logger.hpp"

std::vector<uint8_t> Quazal::Handler::Handle(const QPacket& packet)
{
    switch (packet.m_packetTypeFlags.packetType)
    {
        case QPacketType::SYN:
            return ProcessSYN(packet).Serialize();
        //case QPacketType::CONNECT:
        //    return ProcessCONNECT(packet).Serialize();
        //case QPacketType::DATA:
        //    return ProcessDATA(packet).Serialize();
        //case QPacketType::DISCONNECT:
        //    return ProcessDISCONNECT(packet).Serialize();
        //case QPacketType::PING:
        //    return ProcessPING(packet).Serialize();
        default:
            throw std::runtime_error("Unknown packet type");
    }
}

QPacket Quazal::Handler::ProcessSYN(const QPacket& packet)
{
    QPacket rsp({});

    logger::write("HANDLER", "Processing SYN packet");

    rsp.m_sourceVPort = packet.m_destinationVPort;
    rsp.m_destinationVPort = packet.m_sourceVPort;

    rsp.m_packetTypeFlags.packetType = QPacketType::SYN;
    rsp.m_packetTypeFlags.SetAck(true);

    rsp.m_sessionId = packet.m_sessionId;
    rsp.m_signature = 0;
    rsp.m_sequenceId = 0;
    rsp.m_fragmentId = 0;
    rsp.m_connSignature = 0x12345678;

    return rsp;
}