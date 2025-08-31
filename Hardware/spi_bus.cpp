#include "spi_bus.h"

SpiBus::SpiBus(void (*_CsLow)(), void (*_CsHigh)(), int (*TxRx)(const uint8_t *tx, uint8_t *rx, size_t size)): 
    fCsLow(_CsLow), 
    fCsHigh(_CsHigh), 
    fTxRx(TxRx) {
    if (!fCsLow || !fCsHigh || !fTxRx) {
        throw std::invalid_argument("SpiBus: function pointer is null");
    }
}
