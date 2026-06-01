#include "zlib.h"

#include <stdexcept>
#include <string>

#include "miniz.h"

namespace Quazal::Util::Zlib
{
    std::vector<uint8_t> Compress(const std::vector<uint8_t>& input, int level)
    {
        if (input.empty())
            return {};

        mz_ulong compressedSize = mz_compressBound(static_cast<mz_ulong>(input.size()));
        std::vector<uint8_t> output(compressedSize);

        int result = mz_compress2(
            output.data(),
            &compressedSize,
            input.data(),
            static_cast<mz_ulong>(input.size()),
            level
        );

        if (result != MZ_OK)
            throw std::runtime_error("Compress failed: " + std::to_string(result));

        output.resize(compressedSize);
        return output;
    }

    std::vector<uint8_t> Decompress(
        const std::vector<uint8_t>& input,
        size_t expectedSize
    )
    {
        if (input.empty())
            return {};

        std::vector<uint8_t> output(expectedSize);

        mz_ulong destSize = static_cast<mz_ulong>(expectedSize);

        int result = mz_uncompress(
            output.data(),
            &destSize,
            input.data(),
            static_cast<mz_ulong>(input.size())
        );

        if (result != MZ_OK)
            throw std::runtime_error("Decompress failed: " + std::to_string(result));

        output.resize(destSize);
        return output;
    }

    std::vector<uint8_t> DecompressAuto(const std::vector<uint8_t>& input)
    {
        if (input.empty())
            return {};

        size_t size = input.size() * 4;
        std::vector<uint8_t> output(size);

        mz_ulong destSize = static_cast<mz_ulong>(size);

        while (true)
        {
            int result = mz_uncompress(
                output.data(),
                &destSize,
                input.data(),
                static_cast<mz_ulong>(input.size())
            );

            if (result == MZ_OK)
            {
                output.resize(destSize);
                return output;
            }

            if (result != MZ_BUF_ERROR)
                throw std::runtime_error("DecompressAuto failed: " + std::to_string(result));

            size *= 2;
            output.resize(size);
            destSize = static_cast<mz_ulong>(size);
        }
    }
}