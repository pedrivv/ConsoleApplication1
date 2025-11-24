#pragma once
#include "Mmf_Types.h"
#include "Mmf_Utils.h"

namespace MemVM::IO {

    inline bool Write(Channel& channel, Command cmd, const Request& req, const uint8_t* data = nullptr) noexcept {
        if (req.size > MAX_PAYLOAD - sizeof(Request)) {
            return false;
        }

        for (size_t i = 0; i < sizeof(Request); ++i) {
            channel.payload[i] = ((uint8_t*)&req)[i];
        }
        
        channel.payloadSize = sizeof(Request);

        if (cmd == Command::WRITE_PHYS && data != nullptr) {
            for (size_t i = 0; i < req.size; ++i) {
                channel.payload[sizeof(Request) + i] = data[i];
            }
            channel.payloadSize += req.size;
        }
        
        channel.command = cmd;
        channel.error = Error::NONE;

        SetStatus(channel, Status::BUSY);
        
        return true;
    }

}