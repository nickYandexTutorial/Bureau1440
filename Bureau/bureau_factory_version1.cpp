#include "bureau_factory_version1.h"
#include "bureau_utils.h"
#include "bureau_pack_unpack.h"
#include "crc32.h"

BureauFactory* createBureauFactoryVersion1() {
    BureauFactory* factory = new BureauFactory();
    factory->_fCheckHeader = checkBureauHeader;
    factory->_fFillBureauHeader = fillBureauHeader;
    factory->_fGetBureauSize = []() -> size_t { return sizeof(BureauHeader); };
    factory->_fUnpackBureau = unpackBureau;
    factory->_fPackBureau = packBureau;
    factory->_fCalculateCs = calculate_cs;
    return factory;
}