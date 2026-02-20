#include <windows.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "child") == 0) {
        printf("Child %s: PID=%lu, Parent PID=%s\n", argv[2], GetCurrentProcessId(), argv[3]);
        return 0;
    }

    printf("Parent Process: PID=%lu\n", GetCurrentProcessId());

    HANDLE handles[3];
    for (int i = 0; i < 3; i++) {
        char cmd[100];
        snprintf(cmd, sizeof(cmd), "task4.exe child %d %lu", i + 1, GetCurrentProcessId());

        STARTUPINFO si = { sizeof(si) };
        PROCESS_INFORMATION pi;
        CreateProcess(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
        handles[i] = pi.hProcess;
        CloseHandle(pi.hThread);
    }

    WaitForMultipleObjects(3, handles, TRUE, INFINITE);
    for (int i = 0; i < 3; i++) CloseHandle(handles[i]);
    return 0;
}