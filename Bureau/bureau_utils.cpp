#include "bureau_utils.h"

void* fillBureauHeader(void * const header, const uint32_t size, const uint32_t crc32) {
    
    BureauHeader * const bureauHeader = static_cast<BureauHeader * const>(header);
    if (header) {
        bureauHeader->uniqueBytes[0] = 'B',
        bureauHeader->uniqueBytes[1] = 'U',
        bureauHeader->uniqueBytes[2] = 'R',
        bureauHeader->uniqueBytes[3] = 'E', 
        bureauHeader->version = 1;
        bureauHeader->byteOrder = getSystemByteOrder();
        bureauHeader->size = size;
        bureauHeader->crc32 = crc32;
    }

    return header;
}

bool checkBureauHeader(void const * const header) {
    if (!header)
        return false;
    BureauHeader const * const bureauHeader = static_cast<BureauHeader const * const>(header);
    if (bureauHeader->uniqueBytes[0] != 'B' || 
        bureauHeader->uniqueBytes[1] != 'U' || 
        bureauHeader->uniqueBytes[2] != 'R' || 
        bureauHeader->uniqueBytes[3] != 'E'
    ) // 'BURE' 
        return false;
    if (bureauHeader->version != 1)
        return false;
    if (bureauHeader->byteOrder != LITTLE_ENDIAN && bureauHeader->byteOrder != BIG_ENDIAN)
        return false;
    if (bureauHeader->size < sizeof(BureauHeader))
        return false;
    return true;
}