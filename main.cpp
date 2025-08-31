#include <iostream>
#include <cstring>
#include <functional>
#include <stdexcept>

#include "byte_order.h"
#include "bureau.h"
#include "bureau_header.h"
#include "bureau_pack_unpack.h"
#include "crc32.h"
#include "spi_bus.h"
#include "utils.h"
#include "chip_size.h"
#include "hardware_tranceiver_base.h"
#include "spi_transceiver.h"
#include "mr25h40_spi_transceiver.h"
#include "bureau_utils.h"
#include "bureau_factory.h"
#include "bureau_factory_version1.h"


class BureauManager {
private:
    HardTransceiverBase *_transceiver;
    bool (*_fCheckHeader)(void const * const header);
    void* (*_fFillBureauHeader)(void * const header, const uint32_t size, const uint32_t crc32);
    size_t (*_fGetBureauSize)();
    size_t (*_fUnpackBureau)(void * const data, const size_t maxCount, uint8_t const * const buffer, const size_t bufferSize);
    size_t (*_fPackBureau)(void const * const data, size_t count, uint8_t * const buffer, size_t bufferSize);
    uint32_t (*_fCalculateCs)(uint8_t const * const data, size_t count);
public:
    BureauManager(HardTransceiverBase *transceiver, 
        bool (*fCheckHeader)(void const * const),
        void* (*fillBureauHeader)(void * const, const uint32_t, const uint32_t),
        size_t (*fGetBureauSize)(),
        size_t (*fUnpackBureau)(void * const data, const size_t maxCount, uint8_t const * const buffer, const size_t bufferSize),
        size_t (*fPackBureau)(void const * const data, size_t count, uint8_t * const buffer, size_t bufferSize),
        uint32_t (*fCalculateCs)(uint8_t const * const data, size_t count)):
        _transceiver(transceiver),
        _fCheckHeader(fCheckHeader),
        _fFillBureauHeader(fillBureauHeader),
        _fGetBureauSize(fGetBureauSize),
        _fUnpackBureau(fUnpackBureau),
        _fPackBureau(fPackBureau),
        _fCalculateCs(fCalculateCs)
    {
    }

    BureauManager(HardTransceiverBase *transceiver, BureauFactory* factory) :
        _transceiver(transceiver),
        _fCheckHeader(factory->_fCheckHeader),
        _fFillBureauHeader(factory->_fFillBureauHeader),
        _fGetBureauSize(factory->_fGetBureauSize),
        _fUnpackBureau(factory->_fUnpackBureau),
        _fPackBureau(factory->_fPackBureau),
        _fCalculateCs(factory->_fCalculateCs)
    {
    }

    bool writeBureau(void const * const bureaus, void * bureauHeader, size_t count) {
        if (!_transceiver || !bureaus || !bureauHeader || count == 0)
            return false;

        uint8_t buffer[1024];
        size_t hdrSize = _fGetBureauSize();// sizeof(BureauHeader);
        size_t bureausSize = _fPackBureau(bureaus, count, &buffer[hdrSize], sizeof(buffer) - hdrSize);
        if (bureausSize == 0)    // failed or no data
            return false;
        size_t totalSize = bureausSize + hdrSize;
        if (totalSize < bureausSize) // overflow
            return false;
        if (totalSize > sizeof(buffer))
            return false;
        bureausSize += hdrSize;
        
        _fFillBureauHeader(bureauHeader, bureausSize, _fCalculateCs(&buffer[hdrSize], bureausSize));
        
        std::memcpy(buffer, bureauHeader, sizeof(BureauHeader));
        return _transceiver->write(buffer, 0, totalSize);
    }
    bool readBureau(void * const bureaus, size_t maxSize, size_t &outSize) {
        outSize = 0;
        if (!_transceiver || !bureaus || maxSize == 0)
            return false;

        BureauHeader header;
        if (!_transceiver->read(reinterpret_cast<uint8_t*>(&header), 0, sizeof(BureauHeader)))
            return false;
        if (!_fCheckHeader(&header))
            return false;
        size_t payloadSize = header.size;
        if (payloadSize < sizeof(BureauHeader))
            return false;

        uint8_t *payload = new uint8_t[payloadSize];
        if (!_transceiver->read(payload, sizeof(BureauHeader), payloadSize)) {
            delete[] payload;
            return false;
        }

        uint32_t cs = _fCalculateCs(payload, payloadSize);
        if (cs != header.crc32) {
            delete[] payload;
            return false;
        }

        outSize = _fUnpackBureau(bureaus, maxSize, payload, payloadSize);
        delete[] payload;
        return true;
    }
};

int main()
{

    createBureauFactoryVersion1();
    BureauFactory* factory = createBureauFactoryVersion1();
    SpiBus *bus = new SpiBus(
        [](){},
        [](){},
        [](const uint8_t *tx, uint8_t *rx, size_t size ){ return 0;}
    );
    ChipSize * MR25H40Chip = new ChipSize(524288, 0x100);
    MR25H40SPITransceiver *trabsceiver = new MR25H40SPITransceiver(bus, MR25H40Chip);
    Bureau br;
    br.head_qty = 1;
    br.math_qty = 2;
    br.prog_qty = 3;
    br.salary_sum = 4;

    BureauHeader bureauHeader;

    BureauManager manager(trabsceiver, factory);

    manager.writeBureau(&br, &bureauHeader, 1);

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