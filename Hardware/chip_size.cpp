#include <cstddef>
#include <cstdint>
#include "chip_size.h"


ChipSize::ChipSize(uint32_t size, uint32_t base_addr) : 
    _chipSize(size), 
    _baseAddr(base_addr) {
}

bool ChipSize::inRange(uint32_t addr, size_t size) const {
    return (addr < _chipSize) && (size <= (_chipSize - addr));
}

uint32_t ChipSize::getChipSize() const { 
    return _chipSize;
}

uint32_t ChipSize::getBaseAddr() const { 
    return _baseAddr; 
}
