#pragma once

#include <vector>
#include <cstdint>

namespace Quazal::Util::Zlib
{
    std::vector<uint8_t> Compress(const std::vector<uint8_t>& input, int level = 8);

    std::vector<uint8_t> Decompress(
        const std::vector<uint8_t>& input,
        size_t expectedSize
    );

    std::vector<uint8_t> DecompressAuto(const std::vector<uint8_t>& input);
}