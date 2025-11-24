#include "Vmi/Vmi.h"
#include "Vmi/Vmi_Manage.h"
#include "IO/Mmf_Manage.h"
#include "IO/Mmf_Utils.h"
#include "IO/Mmf_Read.h"
#include "IO/Mmf_Write.h"

namespace MemVM::Vmi {

    Vmi::Vmi(const char* mmfName)
        : m_Mmf(mmfName), m_Valid(false) {
        
        if (!m_Mmf.IsValid()) {
            return;
        }
        
        IO::SharedMemoryBlock* block = m_Mmf.GetBlock();
        if (!block || !block->serverAlive) {
            return;
        }
        
        m_Valid = true;
    }

    Vmi::~Vmi() {
        m_Valid = false;
    }

    bool Vmi::IsValid() const noexcept {
        return m_Valid;
    }

    bool Vmi::IsServerAlive() const noexcept {
        if (!m_Valid) {
            return false;
        }
        
        const IO::SharedMemoryBlock* block = m_Mmf.GetBlock();
        return block && block->serverAlive;
    }

    bool Vmi::ReadData(uint64_t address, void* buffer, uint32_t size) noexcept {
        if (!m_Valid || !buffer) {
            return false;
        }
        
        IO::SharedMemoryBlock* block = m_Mmf.GetBlock();
        if (!block || !block->serverAlive) {
            return false;
        }
        
        uint8_t channelId = IO::FindFreeChannel(block);
        if (channelId == 255) {
            return false;
        }
        
        IO::Channel& channel = block->channels[channelId];
        
        IO::Request request;
        request.address = address;
        request.size = size;
        
        if (!IO::Write(channel, IO::Command::READ_PHYS, request)) {
            return false;
        }
        
        if (!WaitForChannelCompletion(channel)) {
            IO::Reset(channel);
            return false;
        }
        
        if (!IO::ReadResponse(channel, buffer, size)) {
            IO::Reset(channel);
            return false;
        }
        
        IO::Reset(channel);
        
        return true;
    }

    bool Vmi::WriteData(uint64_t address, const void* data, uint32_t size) noexcept {
        if (!m_Valid || !data) {
            return false;
        }
        
        IO::SharedMemoryBlock* block = m_Mmf.GetBlock();
        if (!block || !block->serverAlive) {
            return false;
        }
        
        uint8_t channelId = IO::FindFreeChannel(block);
        if (channelId == 255) {
            return false;
        }
        
        IO::Channel& channel = block->channels[channelId];
        
        IO::Request request;
        request.address = address;
        request.size = size;
        
        const uint8_t* dataBytes = static_cast<const uint8_t*>(data);
        if (!IO::Write(channel, IO::Command::WRITE_PHYS, request, dataBytes)) {
            return false;
        }
        
        if (!WaitForChannelCompletion(channel)) {
            IO::Reset(channel);
            return false;
        }
        
        bool operationSucceeded = (IO::GetStatus(channel) == IO::Status::SUCCESS);
        
        IO::Reset(channel);
        
        return operationSucceeded;
    }
}