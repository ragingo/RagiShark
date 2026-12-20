#include "common/common.h"

#ifdef RAGII_MAC

#include "util/util.h"
#include <iostream>
#include <array>
#include <cstdint>
#include <CommonCrypto/CommonCrypto.h>

namespace
{
    std::string encodeBase64(const uint8_t* data, size_t length)
    {
        static constexpr char alphabet[] =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

        std::string encoded;
        encoded.reserve(((length + 2) / 3) * 4);
        for (size_t i = 0; i < length; i += 3) {
            const size_t remaining = length - i;
            const uint32_t block =
                (static_cast<uint32_t>(data[i]) << 16) |
                (remaining > 1 ? static_cast<uint32_t>(data[i + 1]) << 8 : 0) |
                (remaining > 2 ? static_cast<uint32_t>(data[i + 2]) : 0);

            encoded.push_back(alphabet[(block >> 18) & 0x3f]);
            encoded.push_back(alphabet[(block >> 12) & 0x3f]);
            encoded.push_back(remaining > 1 ? alphabet[(block >> 6) & 0x3f] : '=');
            encoded.push_back(remaining > 2 ? alphabet[block & 0x3f] : '=');
        }
        return encoded;
    }
}

namespace ragii::util
{
    std::string createSha1Hash(std::string_view text)
    {
        std::array<uint8_t, CC_SHA1_DIGEST_LENGTH> digest{};
        CC_SHA1(
            reinterpret_cast<const uint8_t*>(text.data()),
            static_cast<CC_LONG>(text.length()),
            digest.data()
        );
        return encodeBase64(digest.data(), digest.size());
    }

    void outputSystemLastError()
    {
        std::cout << strerror(errno) << std::endl;
    }
}

#endif
