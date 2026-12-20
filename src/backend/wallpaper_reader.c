#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int get_wallpaper(wchar_t path_to_wallpaper[MAX_PATH])
{
    BOOL worked = SystemParametersInfoW(
        SPI_GETDESKWALLPAPER,
        MAX_PATH,
        path_to_wallpaper,
        0);

    if (!worked)
    {
        exit(1);
    }
}