#pragma once
#include "Vmi_Types.h"
#include "../io/Mmf.h"

namespace MemVM::Vmi {

    class Vmi {
    public:
        explicit Vmi(const char* mmfName);
        ~Vmi();
        
        Vmi(const Vmi&) = delete;
        Vmi& operator=(const Vmi&) = delete;
        
        bool IsValid() const noexcept;
        bool IsServerAlive() const noexcept;
        
        bool ReadData(uint64_t address, void* buffer, uint32_t size) noexcept;
        bool WriteData(uint64_t address, const void* data, uint32_t size) noexcept;
        
        template<typename T>
        bool Read(uint64_t address, T& out) noexcept;
        
        template<typename T>
        bool Write(uint64_t address, const T& value) noexcept;

    private:
        IO::Mmf m_Mmf;
        bool m_Valid;
    };

    template<typename T>
    bool Vmi::Read(uint64_t address, T& out) noexcept {
        return ReadData(address, &out, sizeof(T));
    }

    template<typename T>
    bool Vmi::Write(uint64_t address, const T& value) noexcept {
        return WriteData(address, &value, sizeof(T));
    }
}