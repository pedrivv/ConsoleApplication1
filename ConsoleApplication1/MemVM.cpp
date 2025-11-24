
#include "MemVM.h"
#include <iostream>
#include <string>

// This file implements a small dynamic-loader wrapper around a hypothetical MemVM.dll.
// Adjust exported function names to match the actual MemVM implementation you downloaded.

using namespace std;

static HMODULE g_memvm = nullptr;

// typedefs for functions we expect from MemVM.dll (example signatures)
using fn_init_t = bool(__stdcall*)(void);
using fn_getpid_t = DWORD(__stdcall*)(const char*);
using fn_openproc_t = bool(__stdcall*)(DWORD);
using fn_getmod_t = uintptr_t(__stdcall*)(const char*);
using fn_readmem_t = bool(__stdcall*)(uintptr_t, void*, size_t);
using fn_close_t = void(__stdcall*)(void);

static fn_init_t fn_init = nullptr;
static fn_getpid_t fn_getpid = nullptr;
static fn_openproc_t fn_openproc = nullptr;
static fn_getmod_t fn_getmod = nullptr;
static fn_readmem_t fn_readmem = nullptr;
static fn_close_t fn_close = nullptr;

bool MemVM::Init()
{
    if (g_memvm) return true;

    g_memvm = LoadLibraryA("MemVM.dll");
    if (!g_memvm) {
        cerr << "[MemVM] LoadLibrary failed. Make sure MemVM.dll is next to the exe and run as admin." << endl;
        return false;
    }

    // Change these names if the real DLL exports different function names
    fn_init = (fn_init_t)GetProcAddress(g_memvm, "MV_Init");
    fn_getpid = (fn_getpid_t)GetProcAddress(g_memvm, "MV_GetPID");
    fn_openproc = (fn_openproc_t)GetProcAddress(g_memvm, "MV_OpenProcess");
    fn_getmod = (fn_getmod_t)GetProcAddress(g_memvm, "MV_GetModuleBase");
    fn_readmem = (fn_readmem_t)GetProcAddress(g_memvm, "MV_ReadMemory");
    fn_close = (fn_close_t)GetProcAddress(g_memvm, "MV_Close");

    if (!fn_init || !fn_getpid || !fn_openproc || !fn_getmod || !fn_readmem) {
        cerr << "[MemVM] One or more required exports not found in MemVM.dll. Check function names in MemVM.cpp." << endl;
        FreeLibrary(g_memvm);
        g_memvm = nullptr;
        return false;
    }

    return fn_init();
}

DWORD MemVM::GetPID(const char* processName)
{
    if (!fn_getpid) return 0;
    return fn_getpid(processName);
}

bool MemVM::OpenProcess(DWORD pid)
{
    if (!fn_openproc) return false;
    return fn_openproc(pid);
}

uintptr_t MemVM::GetModuleBase(const char* moduleName)
{
    if (!fn_getmod) return 0;
    return fn_getmod(moduleName);
}

bool MemVM::ReadMemory(uintptr_t address, void* buffer, size_t size)
{
    if (!fn_readmem) return false;
    return fn_readmem(address, buffer, size);
}

void MemVM::Close()
{
    if (fn_close) fn_close();
    if (g_memvm) {
        FreeLibrary(g_memvm);
        g_memvm = nullptr;
    }
}