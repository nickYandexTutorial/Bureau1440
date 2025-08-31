#pragma once
#include <cstddef>
#include <cstdint>

class ChipSize {
public:
    ChipSize(uint32_t size, uint32_t base_addr);
    uint32_t getChipSize() const ;
    uint32_t getBaseAddr() const ;
    bool inRange(uint32_t addr, size_t size) const ;
private:
    uint32_t _chipSize;
    uint32_t _baseAddr;
};
