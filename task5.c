#include <windows.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char** argv) {
    const char* name = "Lab004Mem";

    if (argc >= 2 && strcmp(argv[1], "child") == 0) {
        HANDLE hMap = OpenFileMappingA(FILE_MAP_READ, FALSE, name);
        if (!hMap) {
            printf("OpenFileMapping error=%lu\n", (unsigned long)GetLastError());
            return 1;
        }

        char* p = (char*)MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0);
        if (!p) {
            printf("MapViewOfFile error=%lu\n", (unsigned long)GetLastError());
            CloseHandle(hMap);
            return 1;
        }

        printf("Task5 Child read: %s\n", p);

        UnmapViewOfFile(p);
        CloseHandle(hMap);
        return 0;
    }

    HANDLE hMap = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, 256, name);
    if (!hMap) {
        printf("CreateFileMapping error=%lu\n", (unsigned long)GetLastError());
        return 1;
    }

    char* p = (char*)MapViewOfFile(hMap, FILE_MAP_ALL_ACCESS, 0, 0, 0);
    if (!p) {
        printf("MapViewOfFile error=%lu\n", (unsigned long)GetLastError());
        CloseHandle(hMap);
        return 1;
    }

    lstrcpyA(p, "Shared Memory Example");
    printf("Task5 Parent wrote: %s\n", p);

    char exe[MAX_PATH];
    GetModuleFileNameA(NULL, exe, MAX_PATH);

    char cmd[2*MAX_PATH];
    snprintf(cmd, sizeof(cmd), "\"%s\" child", exe);

    STARTUPINFOA si = {0};
    PROCESS_INFORMATION pi = {0};
    si.cb = sizeof(si);

    if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        printf("CreateProcess error=%lu\n", (unsigned long)GetLastError());
        return 1;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    UnmapViewOfFile(p);
    CloseHandle(hMap);
    return 0;
}