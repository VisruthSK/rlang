#include "rlang.h"

#ifdef _WIN32

#include <windows.h>
#include <tlhelp32.h>

r_obj* r_getppid(void) {
    DWORD pid = GetCurrentProcessId();
    HANDLE handle = NULL;
    PROCESSENTRY32W pe = {0};

    pe.dwSize = sizeof(PROCESSENTRY32W);
    handle = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (handle == INVALID_HANDLE_VALUE) {
        r_abort("Can't query parent pid.");
    }

    if (Process32FirstW(handle, &pe)) {
        do {
            if (pe.th32ProcessID == pid) {
                DWORD ppid = pe.th32ParentProcessID;
                CloseHandle(handle);
                return r_int(ppid);
            }
        } while (Process32NextW(handle, &pe));
    }

    /* Should not get here */
    CloseHandle(handle);
    r_stop_internal("Can't find my own process.");
    return r_null;
}

#else

#include <unistd.h>

r_obj* r_getppid(void) {
    return r_int(getppid());
}

#endif
