#include "utils.h"

void addr24_to_bytes(uint32_t src, uint8_t dst[3]) {
    dst[0] = (uint8_t)((src >> 16) & 0xFF);
    dst[1] = (uint8_t)((src >>  8) & 0xFF);
    dst[2] = (uint8_t)( src        & 0xFF);
}