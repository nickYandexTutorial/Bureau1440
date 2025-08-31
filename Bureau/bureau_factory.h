#pragma once
#include <cstddef>  // size_t
#include <cstdint>  // uint8_t, uint32_t

struct BureauFactory {
    bool (*_fCheckHeader)(void const * const header);
    void* (*_fFillBureauHeader)(void * const header, const uint32_t size, const uint32_t crc32);
    size_t (*_fGetBureauSize)();
    size_t (*_fUnpackBureau)(void * const data, const size_t maxCount, uint8_t const * const buffer, const size_t bufferSize);
    size_t (*_fPackBureau)(void const * const data, size_t count, uint8_t * const buffer, size_t bufferSize);
    uint32_t (*_fCalculateCs)(uint8_t const * const data, size_t count);
};
