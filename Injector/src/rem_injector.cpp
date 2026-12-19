#include "headers/rem_injector.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <errhandlingapi.h>
#include <handleapi.h>
#include <libloaderapi.h>
#include <minwinbase.h>
#include <minwindef.h>
#include <processthreadsapi.h>
#include <Psapi.h>
#include <string.h>
#include <synchapi.h>
#include <winbase.h>
#include <winnt.h>
#include <string>
#include <cstring>
#include <memoryapi.h>
#include <format>

using std::string, std::format;

RemInjector::RemInjector() {}


bool RemInjector::start_injection(DWORD process_id, string& path_to_dll, ProgressCallback callback)
{
    if (callback)
    {
        callback(" ");
        callback("[+] Starting operation...");
    }

    HANDLE target_process = get_target_process(process_id);
    if (!target_process)
    {
        return false;
        callback(format("[-] Failed to open process (PID: {}) with desired access. Error: {}", process_id, GetLastError()));
    } 

    callback(format("[*] Opened process: {} (PID: {}) with desired access.", target_process, process_id));

    void* allocated_memory = write_dll_to_process(target_process, path_to_dll);
    if (!allocated_memory)
    {
        callback(format("[-] Failed to write or allocate memory at (Address: {}). Error: {}", allocated_memory, GetLastError()));
        CloseHandle(target_process);
        return false;
    }

    callback(format("[*] Allocated and wrote '{}' to the target process at (Address: {}).", path_to_dll, allocated_memory));

    HMODULE target_kernel32 = get_process_kernel32(target_process);
    if (!target_kernel32)
    {
        // get the current processes kernel32 if the method fails to get it.
        target_kernel32 = GetModuleHandleA("kernel32.dll");
        callback(format("[*] Failed to locate kernel32 in target process; falling back to local module. (Address: {})", static_cast<void*>(target_kernel32)));
    }

    FARPROC load_library_addr = GetProcAddress(target_kernel32, "LoadLibraryA");
    if (!load_library_addr)
    {
        VirtualFreeEx(target_process, allocated_memory, 0, MEM_RELEASE);
        CloseHandle(target_process);
        callback(format("[-] Failed to resolve LoadLibraryA in Kernel32. Error: {}", GetLastError()));
        return false;
    }

    callback(format("[*] Resolved LoadLibraryA from Kernel32 at (Address: {})", reinterpret_cast<uintptr_t>(load_library_addr)));

    bool success = create_remote_thread(target_process, load_library_addr, allocated_memory);
    VirtualFreeEx(target_process, allocated_memory, 0, MEM_RELEASE);
    CloseHandle(target_process);

    if (!success)
    {
        callback(format("[-] Failed to create remote thread. Error: {}", GetLastError()));
    }
    else
    {
        callback("[*] Created remote thread");
    }

    return success;
}

bool RemInjector::create_remote_thread(HANDLE process, FARPROC load_library_addr, void* allocated_memory)
{
    HANDLE rem_thread = CreateRemoteThread(
        process, 
        NULL,
        0, 
        reinterpret_cast<LPTHREAD_START_ROUTINE>(load_library_addr),
        allocated_memory, 
        0, 
        NULL
    );

    if (!rem_thread)
    {
        return false;
    }

    WaitForSingleObject(rem_thread, INFINITE);

    DWORD exit_code = 0;
    GetExitCodeThread(rem_thread, &exit_code);
    CloseHandle(rem_thread);

    if (exit_code == 0)
    {
        return false;
    }

    return true;
}

void* RemInjector::write_dll_to_process(HANDLE process, string path_to_dll)
{
    void* allocated_memory = VirtualAllocEx(
        process,
        NULL,
        static_cast<DWORD>(path_to_dll.size() + 1),
        MEM_COMMIT | MEM_RESERVE,
        PAGE_EXECUTE_READWRITE
    );

    if (!allocated_memory)
    {
        return nullptr;
    }

    if (!WriteProcessMemory(
        process, 
        allocated_memory, 
        path_to_dll.data(), 
        path_to_dll.size() + 1, 
        NULL
    ))
    {
        VirtualFreeEx(process, allocated_memory, 0, MEM_RELEASE);
        return nullptr;
    }

    return allocated_memory;
}

// returns a handle to the target process with desired access
HANDLE RemInjector::get_target_process(const DWORD process_id)
{
    DWORD desired_access = 
        PROCESS_CREATE_THREAD | 
        PROCESS_VM_OPERATION | 
        PROCESS_VM_WRITE | 
        PROCESS_QUERY_INFORMATION |
        PROCESS_VM_READ;

    HANDLE target_process = OpenProcess(
        desired_access, 
        false, 
        process_id
    );

    if (!target_process)
    {
        return nullptr;
    }

    return target_process;
}

// enumerate modules of process and return hmodule of kernel32.dll
HMODULE RemInjector::get_process_kernel32(HANDLE process)
{
    // increase module handles size if not enough
    HMODULE module_handles[1024] = {};

    DWORD buffer = 0;

    if (!EnumProcessModules(
        process,
        module_handles,
        sizeof(module_handles),
        &buffer
    ))
    {
        return nullptr;
    }

    string target_name = "KERNEL32.DLL";

    for (const auto& module_handle : module_handles)
    {   
        char module_base_name[260] = {};
        DWORD module_base = GetModuleBaseNameA(
            process,
            module_handle,
            module_base_name,
            sizeof(module_base_name)
        );

        if (_stricmp(module_base_name, target_name.c_str()) == 0)
        {
            return module_handle;
        }
    }

    return nullptr;
}