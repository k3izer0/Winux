#include <stdio.h>
#include "wallpaper_reader.h"
#include <wchar.h>

void run_matugen(wchar_t *path_of_bg)
{
    STARTUPINFOW startup = {0};
    PROCESS_INFORMATION process = {0};
    startup.cb = sizeof(startup);

    wchar_t pwsh_arg[256];
    swprintf(
        pwsh_arg,
        256,
        L"-NoProfile -Command \"matugen image \\\"%ls\\\" --json hex --source-color-index 0 > colors.json\"",
        path_of_bg);

    WCHAR pwsh_path[MAX_PATH];

    SearchPathW(
        NULL,
        L"pwsh.exe",
        NULL,
        MAX_PATH,
        pwsh_path,
        NULL);

    CreateProcessW(
        pwsh_path,
        pwsh_arg,
        NULL,
        NULL,
        FALSE,
        0,
        NULL,
        NULL,
        &startup,
        &process);

    WaitForSingleObject(process.hProcess, INFINITE);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
}
