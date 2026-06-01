#include "VirtualPort.h"

#include <format>
#include <stdexcept>

namespace Quazal::Protocol
{
    VirtualPort VirtualPort::FromByte(uint8_t byte)
    {
        VirtualPort vp{};
        vp.type = static_cast<StreamType>((byte >> 4) & 0x0F);
        vp.port = byte & 0x0F;
        return vp;
    }

    uint8_t VirtualPort::ToByte() const
    {
        return (static_cast<uint8_t>(type) << 4) | (port & 0x0F);
    }

    std::string VirtualPort::GetStreamType() const
    {
        switch (type)
        {
        case DO:                return "DO";
        case RVAuthentication:  return "RVAuthentication";
        case RVSecure:          return "RVSecure";
        case SandBoxMgmt:       return "SandBoxMgmt";
        case NAT:               return "NAT";
        case SessionDiscovery:  return "SessionDiscovery";
        case NATEcho:           return "NATEcho";
        case Routing:           return "Routing";
        default:                return "Unknown";
        }
    }

    std::string VirtualPort::ToString() const
    {
        return std::format(
            "VirtualPort{{ type: {}, port: {} }}",
            GetStreamType(),
            port
        );
    }
}