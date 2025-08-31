#pragma once

#include <cstddef>
#include <cstdint>

struct HardTransceiverBase
{
    HardTransceiverBase();
    virtual ~HardTransceiverBase();
    virtual bool init();
    virtual void deinit();
    // addr can be unesud (void)addr for interfaces like RS232
    virtual bool write(uint8_t const * const data, uint32_t addr, size_t size) = 0;
    virtual bool read(uint8_t * const data, uint32_t addr, size_t size) = 0;
    void close();
    void open();
    bool isOpened() const;
private:
    bool is_opened;   
};