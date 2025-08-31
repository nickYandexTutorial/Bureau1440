#include "mr25h40_spi_transceiver.h"

MR25H40SPITransceiver::MR25H40SPITransceiver(SpiBus *bus, ChipSize *chipSize):
    SPIInterface(bus, chipSize) {

}

bool MR25H40SPITransceiver::read (uint8_t * const data, const uint32_t addr, const size_t size) {
    if (size == 0) 
        return true;
    if (!data || !_chipSize || !_chipSize->inRange(addr, size)) 
        return false;

    uint8_t hdr[4]; // 1 + 3 cmd + addr24
    hdr[0] = MR25H40_CMD_READ;
    addr24_to_bytes(addr, &hdr[1]);

    _spiBus->fCsLow();
    if (_spiBus->fTxRx(hdr, NULL, sizeof(hdr)) != 0) { 
        _spiBus->fCsHigh(); 
        return false; 
    }
    int ok = _spiBus->fTxRx(NULL, data, size);
    _spiBus->fCsHigh();
    return ok == 0;

}

bool MR25H40SPITransceiver::write(uint8_t const * const data, uint32_t addr, const size_t size) {
    if (size == 0)
        return true;
    if (!_spiBus || !data || !_chipSize || !_chipSize->inRange(addr, size)) 
        return false;

    if (!_cmdWren())
        return false;

    uint8_t hdr[4];
    hdr[0] = MR25H40_CMD_WRITE;
    addr24_to_bytes(addr, &hdr[1]);

    _spiBus->fCsLow();
    if (_spiBus->fTxRx(hdr, NULL, sizeof(hdr)) != 0) { 
        _spiBus->fCsHigh(); 
        return false; 
    }
    int ok = _spiBus->fTxRx(data, NULL, size);
    _spiBus->fCsHigh();

    // После записи WEL обычно сбрасывается — это нормально.
    return ok == 0;
}
// Служебныеные функции
bool MR25H40SPITransceiver::_guardCmd(uint8_t cmd) {
        if (!_spiBus) 
        return false;
    _spiBus->fCsLow();
    int ok = _spiBus->fTxRx(&cmd, NULL, 1);
    _spiBus->fCsHigh();
    return ok == 0;
}

bool MR25H40SPITransceiver::_cmdWren () {
    return _guardCmd(MR25H40_CMD_WREN);
}

bool MR25H40SPITransceiver::_cmdWrdi () {
    return _guardCmd(MR25H40_CMD_WRDI);
}

bool MR25H40SPITransceiver::_cmdSleep() {
    return _guardCmd(MR25H40_CMD_SLEEP);
}

bool MR25H40SPITransceiver::_cmdWake () {
    return _guardCmd(MR25H40_CMD_WAKE);
}

// Работа со статус-регистром / защитой
bool MR25H40SPITransceiver::_cmdRdsr(uint8_t * const sr) {
    if (!_spiBus) 
        return false;
    if (!sr) 
        return false;
    
    uint8_t cmd = MR25H40_CMD_RDSR, rx = 0x00;
    _spiBus->fCsLow();
    if (_spiBus->fTxRx(&cmd, NULL, 1) != 0) { 
        _spiBus->fCsHigh(); 
        return false;
    }
    int ok = _spiBus->fTxRx(NULL, &rx, 1);
    _spiBus->fCsHigh();
    if (ok != 0) 
        return false;

    *sr = rx;
    return true;
}

bool MR25H40SPITransceiver::_cmdWrsr(uint8_t sr) {
    if (!_spiBus) 
        return false;

    uint8_t data[] = { MR25H40_CMD_WRSR, sr };
    _spiBus->fCsLow();
    int ok = _spiBus->fTxRx(data, NULL, sizeof(data));
    _spiBus->fCsHigh();
    return ok == 0;
}

bool MR25H40SPITransceiver::_cmdUnprotectAll(){
    if (!_spiBus) 
        return false;
    // Сброс BP1/BP0, SRWD=0. Требует WREN и WP=High.
    if (!_cmdWren()) 
        return false;
    uint8_t sr = 0;
    // Из-за нюанса "RDSR сразу после READ" — вставим «пустую» команду WRDI перед RDSR на всякий
    _cmdWrdi();
    if (!_cmdRdsr(&sr))
            return false;
    sr &= ~(MR25H40_SR_BP1 | MR25H40_SR_BP0 | MR25H40_SR_SRWD);
    if (!_cmdWren())
        return false;     // после RDSR WEL мог сброситься — перестрахуемся
    return _cmdWrsr(sr);
}