#pragma once
#include <cstddef>  // size_t
#include <cstdint>  // uint8_t, uint32_t
#include "utils.h"  
#include "spi_transceiver.h"

class MR25H40SPITransceiver : public SPIInterface {
private:
    enum { // Команды памяти (см. таблицу в даташите)
        MR25H40_CMD_WREN  = 0x06,
        MR25H40_CMD_WRDI  = 0x04,
        MR25H40_CMD_RDSR  = 0x05,
        MR25H40_CMD_WRSR  = 0x01,
        MR25H40_CMD_READ  = 0x03,
        MR25H40_CMD_WRITE = 0x02,
        MR25H40_CMD_SLEEP = 0xB9,
        MR25H40_CMD_WAKE  = 0xAB,
    };

    enum { // Биты статус-регистра (см. таблицу в даташите)
        MR25H40_SR_SRWD   = (1u<<7),
        MR25H40_SR_BP1    = (1u<<3),
        MR25H40_SR_BP0    = (1u<<2),
        MR25H40_SR_WEL    = (1u<<1)
    };

public:
    MR25H40SPITransceiver(SpiBus *bus, ChipSize *chipSize);
    // Основные операции памяти
    bool read (uint8_t * const data, const uint32_t addr, const size_t size) override ;
    bool write(uint8_t const * const data, uint32_t addr, const size_t size) override ;

private:
    // Служебныеные функции
    bool _guardCmd(uint8_t cmd);
    bool _cmdWren ();
    bool _cmdWrdi ();
    bool _cmdSleep();
    bool _cmdWake ();

    // Работа со статус-регистром / защитой
    bool _cmdRdsr(uint8_t * const sr);
    bool _cmdWrsr(uint8_t sr);
    bool _cmdUnprotectAll();
};