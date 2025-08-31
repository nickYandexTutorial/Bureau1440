#include "byte_order.h"

BYTE_ORDER getSystemByteOrder() {
    uint16_t test = 0x0102;
    uint8_t *p = reinterpret_cast<uint8_t*>(&test);
    if (p[0] == 0x02 && p[1] == 0x01)
        return LITTLE_ENDIAN;
    else
        return BIG_ENDIAN;
}