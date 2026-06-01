#pragma once

#include <vector>

#include "quazal/protocol/packet.h"

using namespace Quazal::Protocol;

namespace Quazal::Handler
{
    std::vector<uint8_t> Handle(const QPacket& packet);

    QPacket ProcessSYN(const QPacket& packet);
    //QPacket ProcessCONNECT(const QPacket& packet);
    //QPacket ProcessDATA(const QPacket& packet);
    //QPacket ProcessDISCONNECT(const QPacket& packet);
    //QPacket ProcessPING(const QPacket& packet);
}