#include "typeflags.h"

namespace Quazal::Protocol
{
    QPacketTypeFlags QPacketTypeFlags::FromU8(uint8_t value)
    {
        QPacketType type;

        switch (value & 0x07)
        {
            case 0: type = QPacketType::SYN; break;
            case 1: type = QPacketType::CONNECT; break;
            case 2: type = QPacketType::DATA; break;
            case 3: type = QPacketType::DISCONNECT; break;
            case 4: type = QPacketType::PING; break;
            case 5: type = QPacketType::USER; break;
            case 6: type = QPacketType::ROUTE; break;
            default: type = QPacketType::RAW; break;
        }

        uint8_t flags = value & 0xF8;

        return { type, flags };
    }

    uint8_t QPacketTypeFlags::ToU8() const
    {
        return (flags & 0xF8) | static_cast<uint8_t>(packetType);
    }

    bool QPacketTypeFlags::IsReliable() const
    {
        return (flags & QPacketFlags::RELIABLE) != 0;
    }

    bool QPacketTypeFlags::HasAck() const
    {
        return (flags & QPacketFlags::ACK) != 0;
    }

    bool QPacketTypeFlags::NeedAck() const
    {
        return (flags & QPacketFlags::NEED_ACK) != 0;
    }

    bool QPacketTypeFlags::HasSize() const
    {
        return (flags & QPacketFlags::HAS_SIZE) != 0;
    }

    void QPacketTypeFlags::SetReliable(bool value)
    {
        if (value) flags |= QPacketFlags::RELIABLE;
        else flags &= ~QPacketFlags::RELIABLE;
    }

    void QPacketTypeFlags::SetAck(bool value)
    {
        if (value) flags |= QPacketFlags::ACK;
        else flags &= ~QPacketFlags::ACK;
    }

    void QPacketTypeFlags::SetNeedAck(bool value)
    {
        if (value) flags |= QPacketFlags::NEED_ACK;
        else flags &= ~QPacketFlags::NEED_ACK;
    }

    void QPacketTypeFlags::SetHasSize(bool value)
    {
        if (value) flags |= QPacketFlags::HAS_SIZE;
        else flags &= ~QPacketFlags::HAS_SIZE;
    }
}