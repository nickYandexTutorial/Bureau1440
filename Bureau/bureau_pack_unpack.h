#pragma once

#include <cstddef>
#include <cstdint>
#include "byte_order.h"

// простая упаковка (без учета порядка байт)
size_t packBureau(void const * const data, size_t count, uint8_t * const buffer, size_t bufferSize);

// упаковка с учетом порядка байт
size_t packBureau(void const * const data, size_t count, uint8_t * const buffer, size_t bufferSize, const BYTE_ORDER byteOrder) ;

// простая распаковка (без учета порядка байт)
size_t unpackBureau(void * const data, const size_t maxCount, uint8_t const * const buffer, const size_t bufferSize);

// распаковка с учетом порядка байт
size_t unpackBureau(void * const data, const size_t maxCount, uint8_t const * const buffer, const size_t bufferSize, BYTE_ORDER byteOrder);

