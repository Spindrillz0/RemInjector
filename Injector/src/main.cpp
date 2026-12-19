#include <ios>
#include <iostream>
#include <string>
#include <iomanip>
#include "headers/rem_injector.hpp"

using std::string;

int main(int argc, char* argv[]) {
    
    DWORD process_id;
    string path_to_dll;

    // accept command line arguments
    if (argc >= 3)
    {
        process_id = static_cast<DWORD>(std::stoul(argv[1]));
        path_to_dll = std::string(argv[2]);
    } 
    else 
    {
        // get the process id
        std::cout << "Process ID (PID): ";
        if (!(std::cin >> process_id) || process_id == 0)
        {
            std::cerr << "Invalid process ID!" << '\n';
            return 1;
        }

        // get the path to the dll
        std::cout << "Path to DLL: ";
        if (!(std::cin >> std::quoted(path_to_dll, '"', '\0')) || path_to_dll.empty())
        {
            std::cerr << "Invalid DLL path!" << '\n';
            return 1;
        }
    }
    
    // instantiate an injector object
    // print the callback message to console
    RemInjector injector;
    bool success = injector.start_injection(
        process_id, 
        path_to_dll,
        [](const string& message)
        {
            std::cout << message << '\n';
        }
    );

    // success messages
    if (success)
    {
        std::cout << "[+] Operation completed sucessfully!" << '\n';
    }
    else
    {
        std::cout << "[-] Operation failed. Verify the process is running and the PID is valid." << '\n';
    }

    // exit logic
    std::cout << '\n' << "Press ENTER key to exit...";
    std::cin.get();

    return 0;
}