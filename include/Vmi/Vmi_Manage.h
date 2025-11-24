#pragma once
#include "Vmi_Types.h"
#include "../io/Mmf.h"
#include "../io/Mmf_Manage.h"
#include "../io/Mmf_Utils.h"
#include <windows.h>

namespace MemVM::Vmi {

    constexpr uint32_t DEFAULT_TIMEOUT_MS = 5000;

    inline bool WaitForChannelCompletion(IO::Channel& channel) noexcept {
        const uint64_t startTime = GetTickCount64();
        
        while (true) {
            IO::Status currentStatus = IO::GetStatus(channel);
            
            if (currentStatus == IO::Status::SUCCESS) {
                return true;
            }
            
            if (currentStatus == IO::Status::FAILED) {
                return false;
            }
            
            const uint64_t elapsedTime = GetTickCount64() - startTime;
            if (elapsedTime >= DEFAULT_TIMEOUT_MS) {
                return false;
            }
            
            Sleep(0);
        }
    }
}