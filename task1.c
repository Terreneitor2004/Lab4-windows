#include <windows.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "child") == 0) {
        printf("Child Process: PID=%lu, Parent PID=%s\n", GetCurrentProcessId(), argv[2]);
        return 0;
    }

    printf("Parent Process: PID=%lu\n", GetCurrentProcessId());

    char cmd[100];
    snprintf(cmd, sizeof(cmd), "task1.exe child %lu", GetCurrentProcessId());

    STARTUPINFO si = { sizeof(si) };
    PROCESS_INFORMATION pi;

    CreateProcess(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);

    Sleep(1000);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return 0;
}