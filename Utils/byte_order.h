#pragma once
#include <cstdint>


enum BYTE_ORDER {
    LITTLE_ENDIAN = 0,
    BIG_ENDIAN = 1
};

BYTE_ORDER getSystemByteOrder();