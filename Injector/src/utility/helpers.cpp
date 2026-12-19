#include <Windows.h>
#include <TlHelp32.h>
#include <handleapi.h>
#include <vector>
#include <utility>
#include <string>
#include <optional>

// ##### UNUSED CODE: for future GUI process picker ##### //

using std::vector, std::pair, std::string, std::optional;

optional<vector<pair<string, DWORD>>> get_processes() 
{
    // get a snapshot of all running processes
    HANDLE hSnapshot = CreateToolhelp32Snapshot(
        TH32CS_SNAPPROCESS, 
        0
    );

    if (hSnapshot == INVALID_HANDLE_VALUE) 
    {
        return std::nullopt;
    }

    // create a struct to hold iterated processes
    PROCESSENTRY32 pe32 = {};
    pe32.dwSize = sizeof(PROCESSENTRY32);

    // hold processes in a paired vector array of process name and process ID
    vector<pair<string, DWORD>> processes;

    if (Process32First(hSnapshot, &pe32)) 
    {
        do 
        {
            string processName = pe32.szExeFile;
            DWORD processID = pe32.th32ProcessID;

            processes.push_back({processName, processID});


        } while (Process32Next(hSnapshot, &pe32));
    }
    else
    {
        CloseHandle(hSnapshot);
        return std::nullopt;
    }

    CloseHandle(hSnapshot);

    return processes;
}