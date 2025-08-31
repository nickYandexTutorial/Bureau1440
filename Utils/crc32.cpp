#include "crc32.h"

uint32_t calculate_cs(uint8_t const * const data, size_t count)
{
    uint32_t cs = 0;
    for (size_t i = 0; i < count; ++i) {
        cs += data[i];
    }
    return cs;
}