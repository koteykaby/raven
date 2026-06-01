#pragma once

#include <cstdint>
#include <string>

namespace Quazal::Protocol 
{
    enum StreamType: uint8_t
    {
        DO = 1,
        RVAuthentication = 2,
        RVSecure = 3,
        SandBoxMgmt = 4,
        NAT = 5,
        SessionDiscovery = 6,
        NATEcho = 7,
        Routing = 8
    };

    struct VirtualPort
    {
        StreamType type;
        uint8_t port;

        static VirtualPort FromByte(uint8_t byte);
        uint8_t ToByte() const;

        std::string GetStreamType() const;
        std::string ToString() const;
    };
}