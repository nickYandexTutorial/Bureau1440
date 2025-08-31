#include <iostream>
#include <cstring>
#include <functional>

inline void addr24_to_bytes(uint32_t src, uint8_t dst[3]) {
    dst[0] = (uint8_t)((src >> 16) & 0xFF);
    dst[1] = (uint8_t)((src >>  8) & 0xFF);
    dst[2] = (uint8_t)( src        & 0xFF);
}

enum BYTE_ORDER {
    LITTLE_ENDIAN = 0,
    BIG_ENDIAN = 1
};

BYTE_ORDER getSystemByteOrder() {
    uint16_t test = 0x0102;
    uint8_t *p = reinterpret_cast<uint8_t*>(&test);
    if (p[0] == 0x02 && p[1] == 0x01)
        return LITTLE_ENDIAN;
    else
        return BIG_ENDIAN;
}

struct Bureau {
    size_t prog_qty;
    uint32_t math_qty; 
    uint8_t head_qty; 
    float salary_sum; 
};

#pragma pack(push, 1)
struct BureauHeader {
    uint8_t uniqueBytes[4];   // 'BURE' = 0x45525542
    uint8_t version;       // версия структуры
    uint8_t byteOrder;      // порядок байт (0 - little-endian, 1 - big-endian)
    uint32_t size;          // длина полезных данных (payload)
    uint32_t crc32;         // CRC32 от payload
};
#pragma pack(pop)

uint32_t calculate_cs(uint8_t const * const data, size_t count)
{
    uint32_t cs = 0;
    for (size_t i = 0; i < count; ++i) {
        cs += data[i];
    }
    return cs;
}

// простая упаковка (без учета порядка байт)
size_t packBureau(void const * const data, size_t count, uint8_t * const buffer, size_t bufferSize) {
    size_t offset = 0;
    Bureau const * const Bureaus = static_cast<Bureau const * const>(Bureaus);
    // лямбда для записи одного поля
    auto writeField = [&](auto const& field) -> bool {
        const size_t size = sizeof(field);
        // безопасная проверка без переполнения: offset + size > bufferSize ?
        if (offset > bufferSize || size > (bufferSize - offset)) 
            return false;
        std::memcpy(buffer + offset, &field, size);
        offset += size;
        return true;
    };

    // C++17 fold expression
    auto writeAll = [&](auto const&... fields) -> bool {
        return (writeField(fields) && ...);   // C++17 fold expression
    };

    for (size_t i = 0; i < count; ++i) {
        if (!writeAll(Bureaus[i].prog_qty,
                    Bureaus[i].math_qty,
                    Bureaus[i].head_qty,
                    Bureaus[i].salary_sum))
        {
            return offset; // выходим на первой же неудачной записи
        }
    }

    return offset;
}

// упаковка с учетом порядка байт
size_t packBureau(void const * const data, size_t count, uint8_t * const buffer, size_t bufferSize, const BYTE_ORDER byteOrder) {
    size_t offset = 0;
    Bureau const * const Bureaus = static_cast<Bureau const * const>(Bureaus);
    // лямбда для записи одного поля
    auto writeField = [&](auto const& field) -> bool {
        const size_t size = sizeof(field);
        // безопасная проверка без переполнения: offset + size > bufferSize ?
        if (offset > bufferSize || size > (bufferSize - offset)) 
            return false;
        if (byteOrder != getSystemByteOrder()) {
            // меняем порядок байт при записи
            for (size_t i = 0; i < size; ++i) {
                reinterpret_cast<uint8_t*>(buffer + offset)[i] = reinterpret_cast<const uint8_t*>(&field)[size - 1 - i];
            }
        }
        else{
            std::memcpy(buffer + offset, &field, size);
        }
        offset += size;
        return true;
    };

    // C++17 fold expression
    auto writeAll = [&](auto const&... fields) -> bool {
        return (writeField(fields) && ...);   // C++17 fold expression
    };

    for (size_t i = 0; i < count; ++i) {
        if (!writeAll(Bureaus[i].prog_qty,
                    Bureaus[i].math_qty,
                    Bureaus[i].head_qty,
                    Bureaus[i].salary_sum))
        {
            return offset; // выходим на первой же неудачной записи
        }
    }

    return offset;
}

// простая распаковка (без учета порядка байт)
size_t unpackBureau(void * const data, const size_t maxCount, uint8_t const * const buffer, const size_t bufferSize){
    size_t offset = 0;
    size_t BureauCount = 0;
    Bureau * const Bureaus = static_cast<Bureau * const>(data);
    // если последняя запись была неполной, то bTemp не будет записан в массив
    Bureau bTemp;

    auto readField = [&](auto& field) -> bool {
        const size_t size = sizeof(field);
        if (offset > bufferSize || size > (bufferSize - offset)) 
            return false;

        std::memcpy(&field, buffer + offset, size);
        offset += size;
        return true;        
    };

    // C++17 fold expression
    auto readAll = [&](auto &... fields) -> bool {
        return (readField(fields) && ...);   // C++17 fold expression
    };

    while( (offset < bufferSize) && (BureauCount < maxCount )){

        if (!readAll(bTemp.prog_qty,
                    bTemp.math_qty,
                    bTemp.head_qty,
                    bTemp.salary_sum))
        {
            return BureauCount; // выходим на первой же неудачной записи
        }

        Bureaus[BureauCount] = bTemp;
        ++BureauCount;
    }
    return BureauCount;
}

// распаковка с учетом порядка байт
size_t unpackBureau(void * const data, const size_t maxCount, uint8_t const * const buffer, const size_t bufferSize, BYTE_ORDER byteOrder){
    size_t offset = 0;
    size_t BureauCount = 0;
    Bureau * const Bureaus = static_cast<Bureau * const>(data);
    // если последняя запись была неполной, то bTemp не будет записан в массив
    Bureau bTemp;

    auto readField = [&](auto& field) -> bool {
        const size_t size = sizeof(field);
        if (offset > bufferSize || size > (bufferSize - offset)) 
            return false;

        if (byteOrder != getSystemByteOrder()) {
            // меняем порядок байт
            uint8_t temp[sizeof(field)];
            std::memcpy(temp, buffer + offset, size);
            for (size_t i = 0; i < size; ++i) {
                reinterpret_cast<uint8_t*>(&field)[i] = temp[size - 1 - i];
            }
            offset += size;
            return true;        
        }
        std::memcpy(&field, buffer + offset, size);
        offset += size;
        return true;        
    };

    // C++17 fold expression
    auto readAll = [&](auto &... fields) -> bool {
        return (readField(fields) && ...);   // C++17 fold expression
    };

    while( (offset < bufferSize) && (BureauCount < maxCount )){

        if (!readAll(bTemp.prog_qty,
                    bTemp.math_qty,
                    bTemp.head_qty,
                    bTemp.salary_sum))
        {
            return BureauCount; // выходим на первой же неудачной записи
        }

        Bureaus[BureauCount] = bTemp;
        ++BureauCount;
    }
    return BureauCount;
}

// class writer/reader
struct HardTransceiverBase
{
    HardTransceiverBase() : is_opened(false) {
    };
    virtual ~HardTransceiverBase() {
        close();    // we dont need is_oepened = false, but it seems better than if (!is_opened) deinit;
    }
    virtual bool init() { 
        return true; 
    }
    virtual void deinit() {
    }
    // addr can be unesud (void)addr for interfaces like RS232
    virtual bool write(uint8_t const * const data, uint32_t addr, size_t size) = 0;
    virtual bool read(uint8_t * const data, uint32_t addr, size_t size) = 0;
    void close() {
        if (is_opened)
            deinit();
        is_opened = false; 
    }
    void open()
    {
        if (is_opened)
            close();
        is_opened = init();
    }

    bool isOpened() const { 
        return is_opened; 
    }
private:
    bool is_opened = false;   
};

class SpiBus {
public:
    SpiBus( void (*_CsLow)(), void (*_CsHigh)(), int (*TxRx)(const uint8_t *tx, uint8_t *rx, size_t size)): 
        fCsLow(_CsLow), 
        fCsHigh(_CsHigh), 
        fTxRx(TxRx) {
            if (fCsLow == nullptr || fCsHigh == nullptr || fTxRx == nullptr) {
                throw std::invalid_argument("SpiBus: function pointer is null");
            }
    }
    ~SpiBus() = default;
    void (*fCsLow)();   // функция выставляет в LOW
    void (*fCsHigh)();
    // Полный дуплекс: передаёт tx[size] и читает в rx[size] (любая сторона может быть NULL)
    int  (*fTxRx)(const uint8_t *tx, uint8_t *rx, size_t size);


};

class ChipSize {
public:
    ChipSize(uint32_t size, uint32_t base_addr) 
        : _chipSize(size), _baseAddr(base_addr) {

    }
    uint32_t getChipSize() const { 
        return _chipSize;
    }
    uint32_t getBaseAddr() const { 
        return _baseAddr; 
    }
    bool inRange(uint32_t addr, size_t size) const {
        return (addr < _chipSize) && (size <= (_chipSize - addr));
    }
private:
    uint32_t _chipSize;
    uint32_t _baseAddr;
};

class SPIInterface : public HardTransceiverBase {
protected:
    SpiBus *_spiBus;
    ChipSize *_chipSize;
public:
    SPIInterface(SpiBus *bus, ChipSize *chipSize) : 
        _spiBus(bus), 
        _chipSize(chipSize), 
        HardTransceiverBase() {
    }
    virtual bool write(uint8_t const * const data, const uint32_t addr, const size_t size) = 0;
    virtual bool read(uint8_t * const data, const uint32_t addr, const size_t size) = 0;
};

class MR25H40SPIInterface : public SPIInterface {
private:
    enum {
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
    // Основные операции памяти
    bool read (uint8_t * const data, const uint32_t addr, const size_t size) override {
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

    bool write(uint32_t addr, uint8_t const * const data, const size_t size) {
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
private:
    // Служебныеные функции
    bool _guardCmd(uint8_t cmd) {
         if (!_spiBus) 
            return false;
        _spiBus->fCsLow();
        int ok = _spiBus->fTxRx(&cmd, NULL, 1);
        _spiBus->fCsHigh();
        return ok == 0;
    }

    bool _cmdWren () {
        return _guardCmd(MR25H40_CMD_WREN);
    }

    bool _cmdWrdi () {
        return _guardCmd(MR25H40_CMD_WRDI);
    }

    bool _cmdSleep() {
        return _guardCmd(MR25H40_CMD_SLEEP);
    }

    bool _cmdWake () {
        return _guardCmd(MR25H40_CMD_WAKE);
    }

    // Работа со статус-регистром / защитой
    bool _cmdRdsr(uint8_t * const sr){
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

    bool _cmdWrsr(uint8_t sr) {
        if (!_spiBus) 
            return false;

        uint8_t data[] = { MR25H40_CMD_WRSR, sr };
        _spiBus->fCsLow();
        int ok = _spiBus->fTxRx(data, NULL, sizeof(data));
        _spiBus->fCsHigh();
        return ok == 0;
    }

    bool _cmdUnprotectAll(){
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
};

void* fillBureauHeader(void * const header, const uint32_t size, const uint32_t crc32) {
    
    BureauHeader * const bureauHeader = static_cast<BureauHeader * const>(header);
    if (header) {
        bureauHeader->uniqueBytes[0] = 'B',
        bureauHeader->uniqueBytes[1] = 'U',
        bureauHeader->uniqueBytes[2] = 'R',
        bureauHeader->uniqueBytes[3] = 'E', 
        bureauHeader->version = 1;
        bureauHeader->byteOrder = getSystemByteOrder();
        bureauHeader->size = size;
        bureauHeader->crc32 = crc32;
    }

    return header;
}

bool checkBureauHeader(void const * const header) {
    if (!header)
        return false;
    BureauHeader const * const bureauHeader = static_cast<BureauHeader const * const>(header);
    if (bureauHeader->uniqueBytes[0] != 'B' || 
        bureauHeader->uniqueBytes[1] != 'U' || 
        bureauHeader->uniqueBytes[2] != 'R' || 
        bureauHeader->uniqueBytes[3] != 'E'
    ) // 'BURE' 
        return false;
    if (bureauHeader->version != 1)
        return false;
    if (bureauHeader->byteOrder != LITTLE_ENDIAN && bureauHeader->byteOrder != BIG_ENDIAN)
        return false;
    if (bureauHeader->size < sizeof(BureauHeader))
        return false;
    return true;
}

class BureauManager {
private:
    HardTransceiverBase *_transceiver;
    bool (*_fCheckHeader)(void const * const header);
    void* (*_fFillBureauHeader)(void * const header, const uint32_t size, const uint32_t crc32);
    size_t (*_fGetBureauSize)();
public:
    BureauManager(HardTransceiverBase *transceiver, 
        bool (*fCheckHeader)(void const * const),
        void* (*fillBureauHeader)(void * const, const uint32_t, const uint32_t),
        size_t (*fGetBureauSize)()):
        _transceiver(transceiver),
        _fCheckHeader(fCheckHeader),
        _fFillBureauHeader(fillBureauHeader),
        _fGetBureauSize(fGetBureauSize)
    {
    }

    bool writeBureau(void const * const bureaus, void * bureauHeader, size_t count) {
        if (!_transceiver || !bureaus || !bureauHeader || count == 0)
            return false;

        uint8_t buffer[1024];
        size_t hdrSize = _fGetBureauSize();// sizeof(BureauHeader);
        size_t bureausSize = packBureau(bureaus, count, &buffer[hdrSize], sizeof(buffer) - hdrSize);
        if (bureausSize == 0)    // failed or no data
            return false;
        size_t totalSize = bureausSize + hdrSize;
        if (totalSize < bureausSize) // overflow
            return false;
        if (totalSize > sizeof(buffer))
            return false;
        bureausSize += hdrSize;
        
        _fFillBureauHeader(bureauHeader, bureausSize, calculate_cs(&buffer[hdrSize], bureausSize));
        
        std::memcpy(buffer, bureauHeader, sizeof(BureauHeader));
        return _transceiver->write(buffer, 0, totalSize);
    }
    bool readBureau(Bureau * const bureaus, size_t maxSize, size_t &outSize) {
        outSize = 0;
        if (!_transceiver || !bureaus || maxSize == 0)
            return false;

        BureauHeader header;
        if (!_transceiver->read(reinterpret_cast<uint8_t*>(&header), 0, sizeof(BureauHeader)))
            return false;
        if (!checkBureauHeader(&header))
            return false;
        size_t payloadSize = header.size;
        if (payloadSize < sizeof(BureauHeader))
            return false;

        
        
        uint8_t *payload = new uint8_t[payloadSize];
        if (!_transceiver->read(payload, sizeof(BureauHeader), payloadSize)) {
            delete[] payload;
            return false;
        }

        uint32_t cs = calculate_cs(payload, payloadSize);
        if (cs != header.crc32) {
            delete[] payload;
            return false;
        }

        outSize = unpackBureau(bureaus, maxSize, payload, payloadSize);
        delete[] payload;
        return true;
    }
};

class BureauFactory {

public:
    bool (*_fCheckHeader)(void const * const header);
    void* (*_fFillBureauHeader)(void * const header, const uint32_t size, const uint32_t crc32);
    size_t (*_fGetBureauSize)();
};

BureauFactory* createBureauFactoryVersion1() {
    BureauFactory* factory = new BureauFactory();
    factory->_fCheckHeader = checkBureauHeader;
    factory->_fFillBureauHeader = fillBureauHeader;
    factory->_fGetBureauSize = []() -> size_t { return sizeof(BureauHeader); };
    return factory;
}

int main()
{

    createBureauFactoryVersion1();
    BureauFactory* factpry = createBureauFactoryVersion1();

    BureauManager manager(nullptr, factpry->_fCheckHeader, factpry->_fFillBureauHeader, factpry->_fGetBureauSize);

    Bureau bureaus[2] = { {10, 20, 3, 4000.16}, {15, 25, 4, 5000.0} };
    Bureau bureaus2[2] = { {25, 30, 4, 3000.0}, {17, 15, 1, 1000.0} };
    uint8_t buffer[100];
    size_t offset;
    size_t bureausCount;

    offset = packBureau(bureaus, 2, buffer, 33);
    std::cout << "Packed size: " << offset << std::endl;
    bureausCount = unpackBureau(bureaus2, 2, buffer, offset);

    std::cout << "Unpacked data (" << bureausCount << ") " << std::endl;
    for (size_t i = 0; i < 2; ++i){
        std::cout << "Bureau " << i << ": " 
                  << bureaus2[i].prog_qty << ", "
                  << bureaus2[i].math_qty << ", "
                  << (int)bureaus2[i].head_qty << ", "
                  << bureaus2[i].salary_sum << std::endl;
    }

    return 0;
}