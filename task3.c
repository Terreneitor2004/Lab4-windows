#include <windows.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "child") == 0) {
        HANDLE hRead = (HANDLE)(ULONG_PTR)atoll(argv[2]);
        char buffer[256] = {0};
        DWORD bytesRead;
        ReadFile(hRead, buffer, sizeof(buffer), &bytesRead, NULL);
        printf("Child Process: Received \"%s\"\n", buffer);
        CloseHandle(hRead);
        return 0;
    }

    HANDLE hRead, hWrite;
    SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };
    CreatePipe(&hRead, &hWrite, &sa, 0);

    char cmd[100];
    snprintf(cmd, sizeof(cmd), "task3.exe child %llu", (unsigned long long)(ULONG_PTR)hRead);

    STARTUPINFO si = { sizeof(si) };
    PROCESS_INFORMATION pi;
    CreateProcess(NULL, cmd, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi);
    CloseHandle(hRead);

    const char *msg = "Hello from Parent";
    DWORD written;
    printf("Parent Process: Writing \"%s\"\n", msg);
    WriteFile(hWrite, msg, strlen(msg), &written, NULL);
    CloseHandle(hWrite);

    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return 0;
}