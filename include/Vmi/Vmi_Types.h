#pragma once
#include "../io/Mmf_Types.h"

namespace MemVM::Vmi {

    struct ChannelRequest {
        uint8_t channelId;
        bool success;
        IO::Error error;
    };
} 