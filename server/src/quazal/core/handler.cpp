#include <stdexcept>

#include "handler.h"
#include "logger.hpp"
#include "stream.hpp"
#include "rmc.h"

#include "quazal/util/rc4.h"

std::vector<uint8_t> Quazal::Handler::Handle(const QPacket& packet)
{
    switch (packet.m_packetTypeFlags.packetType)
    {
        case QPacketType::SYN:
            return ProcessSYN(packet).Serialize();
        case QPacketType::CONNECT:
            return ProcessCONNECT(packet).Serialize();
        case QPacketType::DATA:
            return ProcessDATA(packet).Serialize();
        case QPacketType::DISCONNECT:
            return ProcessDISCONNECT(packet).Serialize();
        case QPacketType::PING:
            return ProcessPING(packet).Serialize();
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
QPacket Send_Ack(const QPacket& packet){
    QPacket rsp({});

    rsp.m_sourceVPort = packet.m_destinationVPort;
    rsp.m_destinationVPort = packet.m_sourceVPort;

    rsp.m_packetTypeFlags.SetAck(true);

    rsp.m_sessionId = packet.m_sessionId;
    rsp.m_signature = 0x7F260001;
    rsp.m_sequenceId = packet.m_sequenceId;

    return rsp;
}   
QPacket Quazal::Handler::ProcessPING(const QPacket& packet)
{
    logger::write("HANDLER", "Processing PING packet");

    QPacket rsp = Send_Ack(packet);
    rsp.m_packetTypeFlags.packetType = QPacketType::PING;
    return rsp;
}
QPacket Quazal::Handler::ProcessDISCONNECT(const QPacket& packet){
    logger::write("HANDLER", "Processing DISCONNECT packet");

    QPacket rsp = Send_Ack(packet);
    rsp.m_packetTypeFlags.packetType = QPacketType::DISCONNECT;
    return rsp;
}
QPacket Quazal::Handler::ProcessCONNECT(const QPacket& packet){
    QPacket modified_packet(packet);
    Stream stream(modified_packet.m_payload);
    uint32_t payload_size = stream.Read<uint32_t>();
    logger::write("HANDLER", "Processing CONNECT packet");
    if(payload_size > 0){
        QPacket rsp({});

        rsp.m_sourceVPort = modified_packet.m_destinationVPort;
        rsp.m_destinationVPort = modified_packet.m_sourceVPort;

        rsp.m_packetTypeFlags.SetAck(true);
        rsp.m_packetTypeFlags.packetType = QPacketType::CONNECT;

        rsp.m_sessionId = modified_packet.m_sessionId;
        rsp.m_signature = 0x7F270001;
        rsp.m_sequenceId = modified_packet.m_sequenceId;
        rsp.m_connSignature = 0x12345678;

        stream.Skip(payload_size);
        uint32_t ticket_size = stream.Read<uint32_t>();
        std::vector<uint8_t> buff = stream.ReadBytes(ticket_size);
        std::vector<uint8_t> sessin_key_bytes = { 0x9C, 0xB0, 0x1D, 0x7A, 0x2C, 0x5A, 0x6C, 0x5B, 0xED, 0x12, 0x68, 0x45, 0x69, 0xAE, 0x09, 0x0D }; // To change
        std::string session_key(sessin_key_bytes.begin(), sessin_key_bytes.end());
        buff = Quazal::Util::RC4_Decrypt(buff,session_key);
        Stream out(buff);
        out.Skip(8);
        uint32_t response_code = out.Read<uint32_t>();
        Stream payload;
        payload.Write<uint32_t>(4); // Length
        payload.Write<uint32_t>(response_code);
        rsp.m_payload = payload.GetData();
        return rsp;
    } else {
        QPacket rsp = Send_Ack(modified_packet);
        rsp.m_packetTypeFlags.packetType = QPacketType::CONNECT;
        return rsp;
    }
}
QPacket Quazal::Handler::ProcessDATA(const QPacket& packet){
    QPacket rsp = Send_Ack(packet);
    rsp.m_packetTypeFlags.packetType = QPacketType::DATA;
    Quazal::Protocol::RMC::Request::Request(packet.m_payload);
    return rsp;
}