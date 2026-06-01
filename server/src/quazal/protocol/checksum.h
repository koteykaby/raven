#pragma once

#include <cstdint>
#include <cstddef>

namespace Quazal::Protocol
{
    uint8_t GetProtocolSetting(uint8_t protocol);

    uint8_t MakeChecksum(const uint8_t* data, size_t length, uint8_t setting = 0xFF);
}