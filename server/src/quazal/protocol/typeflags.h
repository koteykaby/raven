#pragma once

#include <cstdint>

namespace Quazal::Protocol
{
    enum class QPacketType : uint8_t
    {
        SYN = 0,
        CONNECT = 1,
        DATA = 2,
        DISCONNECT = 3,
        PING = 4,
        USER = 5,
        ROUTE = 6,
        RAW = 7
    };

    namespace QPacketFlags
    {
        constexpr uint8_t ACK      = 1 << 3;
        constexpr uint8_t RELIABLE = 1 << 4;
        constexpr uint8_t NEED_ACK = 1 << 5;
        constexpr uint8_t HAS_SIZE = 1 << 6;
    }

    struct QPacketTypeFlags
    {
        QPacketType packetType{};
        uint8_t flags{};

        static QPacketTypeFlags FromU8(uint8_t value);
        uint8_t ToU8() const;

        bool IsReliable() const;
        bool HasAck() const;
        bool NeedAck() const;
        bool HasSize() const;

        void SetReliable(bool value);
        void SetAck(bool value);
        void SetNeedAck(bool value);
        void SetHasSize(bool value);
    };
}