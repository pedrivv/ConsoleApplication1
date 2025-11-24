
#pragma once

#include <Windows.h>
#include <cstdint>

namespace MemVM {
    // Wrapper functions used by this example. If actual MemVM API differs, adapt implementations in MemVM.cpp
    bool Init();
    DWORD GetPID(const char* processName);
    bool OpenProcess(DWORD pid);
    uintptr_t GetModuleBase(const char* moduleName);
    bool ReadMemory(uintptr_t address, void* buffer, size_t size);
    void Close();
}