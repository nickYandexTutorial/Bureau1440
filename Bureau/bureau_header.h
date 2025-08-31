#pragma once
#include <cstdint>

#pragma pack(push, 1)
struct BureauHeader {
    uint8_t uniqueBytes[4];     // 'BURE' = 0x45525542
    uint8_t version;            // версия структуры
    uint8_t byteOrder;          // порядок байт (0 - little-endian, 1 - big-endian)
    uint32_t size;              // длина полезных данных (data)
    uint32_t crc32;             // CRC32 от data
};
#pragma pack(pop)
