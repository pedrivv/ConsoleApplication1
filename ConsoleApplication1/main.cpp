
#include <Windows.h>
#include <iostream>
#include <vector>
#include <iomanip>
#include <thread>
#include "MemVM.h"
#include "Offsets.h"

template<typename T>
T Read(uintptr_t addr)
{
    T value{};
    if (!MemVM::ReadMemory(addr, &value, sizeof(T))) {
        // read failed; return zero-initialized value
    }
    return value;
}

int main()
{
    SetConsoleTitleA("MemVM External - Simple Reader");
    std::cout << "MemVM External - Simple Reader\n";

    if (!MemVM::Init()) {
        std::cout << "Failed to initialize MemVM.\n";
        system("pause");
        return 0;
    }

    // change this to your emulator executable if different
    const char* emulatorExe = "HD-Player.exe";

    DWORD pid = MemVM::GetPID(emulatorExe);
    if (!pid) {
        std::cout << "Could not find emulator process (" << emulatorExe << "). Make sure it's running.\n";
        MemVM::Close();
        system("pause");
        return 0;
    }

    std::cout << "Found emulator pid: " << pid << "\n";

    if (!MemVM::OpenProcess(pid)) {
        std::cout << "Failed to open emulator process via MemVM.\n";
        MemVM::Close();
        system("pause");
        return 0;
    }

    uintptr_t gameBase = MemVM::GetModuleBase("libil2cpp.so");
    std::cout << std::hex << std::showbase;
    std::cout << "GameBase (libil2cpp.so): " << gameBase << std::dec << "\n";

    while (true) {
        uintptr_t localPlayerPtr = Read<uintptr_t>(gameBase + Offsets::LocalPlayer);
        if (!localPlayerPtr) {
            std::cout << "LocalPlayer ptr == 0\n";
            std::this_thread::sleep_for(std::chrono::seconds(1));
            continue;
        }

        uintptr_t avatar = Read<uintptr_t>(localPlayerPtr + Offsets::Avatar);
        bool isDead = Read<bool>(localPlayerPtr + Offsets::Player_IsDead);

        // read player name: assuming ASCII/utf8 null-terminated around Player_Name offset
        char namebuf[128] = { 0 };
        MemVM::ReadMemory(avatar + Offsets::Player_Name, namebuf, sizeof(namebuf) - 1);

        std::cout << "==============================\n";
        std::cout << "LocalPlayer ptr: 0x" << std::hex << localPlayerPtr << std::dec << "\n";
        std::cout << "Name: " << namebuf << "\n";
        std::cout << "IsDead: " << (isDead ? "YES" : "NO") << "\n";

        // read head bone local vector (if Bone pointer exists)
        uintptr_t headBonePtr = Read<uintptr_t>(avatar + Bones::Head);
        if (headBonePtr) {
            float headPos[3] = { 0 };
            MemVM::ReadMemory(headBonePtr, headPos, sizeof(headPos));
            std::cout << "HeadPos: (" << headPos[0] << ", " << headPos[1] << ", " << headPos[2] << ")\n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    MemVM::Close();
    return 0;
}