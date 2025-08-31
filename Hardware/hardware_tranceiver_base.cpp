#include "hardware_tranceiver_base.h"


HardTransceiverBase::HardTransceiverBase() : is_opened(false) {
    // pass
}

HardTransceiverBase::~HardTransceiverBase() {
    close();
}

bool HardTransceiverBase::init() { 
    return true; 
}

void HardTransceiverBase::deinit() {
    // pass
}
    
void HardTransceiverBase::close() {
    if (is_opened)
        deinit();
    is_opened = false; 
}
void HardTransceiverBase::open()
{
    if (is_opened)
        close();
    is_opened = init();
}

bool HardTransceiverBase::isOpened() const { 
    return is_opened; 
}