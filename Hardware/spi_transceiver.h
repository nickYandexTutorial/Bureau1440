#pragma once
#include <cstddef>  // size_t
#include <cstdint>  // uint8_t, uint32_t
#include "spi_bus.h"
#include "chip_size.h"
#include "hardware_tranceiver_base.h"

class SPIInterface : public HardTransceiverBase {
protected:
    SpiBus *_spiBus;
    ChipSize *_chipSize;
public:
    SPIInterface(SpiBus *bus, ChipSize *chipSize) ;
    virtual bool write(uint8_t const * const data, const uint32_t addr, const size_t size) = 0;
    virtual bool read(uint8_t * const data, const uint32_t addr, const size_t size) = 0;
};