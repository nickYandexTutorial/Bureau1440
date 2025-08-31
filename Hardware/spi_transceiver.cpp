#include "spi_transceiver.h"

SPIInterface::SPIInterface(SpiBus *bus, ChipSize *chipSize) : 
    HardTransceiverBase(),
    _spiBus(bus), 
    _chipSize(chipSize) {
}