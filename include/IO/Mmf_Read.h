#pragma once
#include "Mmf_Types.h"

namespace MemVM::IO {

    inline Request Read(const Channel& channel) noexcept {
        Request req;
        
        for (size_t i = 0; i < sizeof(Request); ++i) {
            ((uint8_t*)&req)[i] = channel.payload[i];
        }
        
        return req;
    }

    inline bool ReadResponse(const Channel& channel, void* buffer, size_t size) noexcept {
        if (size > channel.payloadSize) {
            return false;
        }
        
        if (size > MAX_PAYLOAD) {
            return false;
        }
        
        uint8_t* destination = static_cast<uint8_t*>(buffer);
        
        for (size_t i = 0; i < size; ++i) {
            destination[i] = channel.payload[i];
        }
        
        return true;
    }
}