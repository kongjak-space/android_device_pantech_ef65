// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace pantech::ef65 {

inline constexpr size_t kFactoryRecordSize = 10;
inline constexpr size_t kAddressSize = 18;

// S0225122 libsky_bluetooth.so reads sector 0x36800, checks this tag,
// and formats the six bytes following it in reverse order.
inline bool DecodeFactoryAddress(const uint8_t* record, size_t size,
                                 char (&address)[kAddressSize]) {
    constexpr uint8_t signature[] = {0xa7, 0x40, 0x09, 0xe2};
    if (size < kFactoryRecordSize ||
        std::memcmp(record, signature, sizeof(signature)) != 0) {
        return false;
    }

    uint8_t nonzero = 0;
    for (size_t i = sizeof(signature); i < kFactoryRecordSize; ++i) {
        nonzero |= record[i];
    }
    if (nonzero == 0 || (record[9] & 1) != 0) {
        return false;
    }

    return std::snprintf(address, sizeof(address), "%02X:%02X:%02X:%02X:%02X:%02X",
                         record[9], record[8], record[7], record[6], record[5],
                         record[4]) == static_cast<int>(kAddressSize - 1);
}

}  // namespace pantech::ef65
