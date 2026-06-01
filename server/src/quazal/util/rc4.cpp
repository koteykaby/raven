#include "rc4.h"

#include <vector>
#include <string>
#include <cstdint>

namespace Quazal::Util {
    static void swap_bytes(uint8_t& a, uint8_t& b) {
        uint8_t tmp = a;
        a = b;
        b = tmp;
    }

    static void RC4_Init(uint8_t s[256], const std::string& key) {
        for (int i = 0; i < 256; ++i)
            s[i] = static_cast<uint8_t>(i);

        int j = 0;
        for (int i = 0; i < 256; ++i) {
            j = (j + s[i] + static_cast<uint8_t>(key[i % key.size()])) & 0xFF;
            swap_bytes(s[i], s[j]);
        }
    }
    std::vector<uint8_t> RC4_Encrypt(const std::vector<uint8_t>& data, const std::string& key) {
        uint8_t s[256];
        RC4_Init(s, key);

        std::vector<uint8_t> output(data.size());
        int i = 0, j = 0;

        for (size_t n = 0; n < data.size(); ++n) {
            i = (i + 1) & 0xFF;
            j = (j + s[i]) & 0xFF;
            swap_bytes(s[i], s[j]);
            uint8_t k = s[(s[i] + s[j]) & 0xFF];
            output[n] = data[n] ^ k;
        }

        return output;
    }

    std::vector<uint8_t> RC4_Decrypt(const std::vector<uint8_t>& data, const std::string& key) {
        return RC4_Encrypt(data, key);
    }
}