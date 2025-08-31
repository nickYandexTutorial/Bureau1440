#pragma once
#include <iostream>
#include <cstring>  // memcpy
#include <functional>
#include <stdexcept>
#include "byte_order.h"
#include "bureau.h"
#include "bureau_header.h"
#include "bureau_pack_unpack.h"

void* fillBureauHeader(void * const header, const uint32_t size, const uint32_t crc32);
bool checkBureauHeader(void const * const header);