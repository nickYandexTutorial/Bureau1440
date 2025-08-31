#include "bureau.h"
#include "byte_order.h"
#include "bureau_pack_unpack.h"
#include <cstring>  // memcpy
#include <iostream>


// простая упаковка (без учета порядка байт)
size_t packBureau(void const * const data, size_t count, uint8_t * const buffer, size_t bufferSize) {
    size_t offset = 0;
    Bureau const * const Bureaus = static_cast<Bureau const * const>(data);

    // лямбда для записи одного поля
    auto writeField = [&](auto const& field) -> bool {
        const size_t size = sizeof(field);
        // безопасная проверка без переполнения: offset + size > bufferSize ?
        if (offset > bufferSize || size > (bufferSize - offset)) {
            return false;
        }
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
                    Bureaus[i].salary_sum)) {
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
        else {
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
