#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>

class SpiBus {
public:
    SpiBus( void (*_CsLow)(), void (*_CsHigh)(), int (*TxRx)(const uint8_t *tx, uint8_t *rx, size_t size));
    ~SpiBus() = default;
    void (*fCsLow)();   // функция выставляет в LOW
    void (*fCsHigh)();
    // Полный дуплекс: передаёт tx[size] и читает в rx[size] (любая сторона может быть NULL)
    int  (*fTxRx)(const uint8_t *tx, uint8_t *rx, size_t size);
};