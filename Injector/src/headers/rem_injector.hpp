#pragma once

#include <Windows.h>
#include <winnt.h>
#include <string>
#include <functional>

using std::string;

using ProgressCallback = std::function<void(const string&)>;

class RemInjector {
public:
    RemInjector();

    bool start_injection(
        DWORD process_id, 
        string& path_to_dll,
        ProgressCallback callback
    );

private:

    bool create_remote_thread(HANDLE process, FARPROC load_library_addr, void* allocated_memory);

    void* write_dll_to_process(HANDLE process, string path_to_dll);

    HANDLE get_target_process(DWORD process_id);

    HMODULE get_process_kernel32(HANDLE process);

};