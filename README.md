# RemInjector

A simple DLL injector built using the Windows API.

## How to Use

RemInjector accepts **two command-line arguments:**

1. **Process ID (PID):** The ID of the running process. 
2. **DLL Path:** The file path to the DLL you want to inject.
   

| Parameter | Description |
| ---------- | ---------- |
| Param0 | Process ID (processID) |
| Param1 | Path to DLL (pathToDLL) |


### Comand-Line Usage

You can pass arguments directly through the command line.

First, make sure your in the same directory where RemInjector.exe is located. Then, run the following command, replacing the example values with your actual process ID and DLL path.


```
Reminjector.exe 77777 "Path/To/Your/DLL.dll"
```


| Argument | Example | Description |
| ---------- | ---------- | ---------- |
| Executable | RemInjector.exe | The injector executable |
| Process ID | 77777 | The target process ID |
| DLL Path | "Path/To/Your/DLL.dll" | The path to the DLL you want to inject |


### Direct Usage

You can also launch RemInjector.exe directly without providing any command-line arguments.

The program will prompt you to enter the required information through the console.


Step 1: Enter the target process ID.

```
Process ID (PID): 
```

Step 2: Enter the path to your DLL.

```
Path to DLL: 
```


## Antivirus Notice

Your browser or antivirus software may flag or block RemInjector as potentially malicious software due to its DLL injection functionality.

If you dont wanna run a potentially flagged executable, you can build RemInjector yourself directly from the source code using the provided build.bat script.

To build the executable, make sure you have the required dependencies and clang++ properly configured in your system's PATH environment variable.

## Disclaimer

RemInjector is intended strictly for legitimate and authorized purposes, such as testing, authorized modding and development.

Do not use this tool for malicious activities or to interfere with processes without proper authorization. Only use it on processes you own or have permission to interact with.

## Limitation of Liability

This software is provided "AS IS", without warranties of any kind, either express or implied.

The developer assumes no responsibility or liability for any damage, data loss, system instability, or other consequences resulting from the use or misuse of this software.

By using this software, you acknowledge that you are solely responsible for how it is used and for ensuring that your use complies with all applicable laws and regulations.
