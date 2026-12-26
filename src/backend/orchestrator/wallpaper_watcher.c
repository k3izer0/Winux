/*@author : k3izer0

you might now think that this wallpaper watcher
uses a super elegent solution, but it just uses
a periodic check to detect whether a new wallpaper
was applied. Boring, but an effective methode

*/

#include <string.h>
#include <stdio.h>
#include <init_logger.h>
#include "main.h"
#include "wallpaper_reader.h"
#include <windows.h>

void wallpaper_watcher()
{

    log_info("wallpaper watcher initilized successfully!");

    wchar_t previous_wallpaper[MAX_PATH];
    get_wallpaper(previous_wallpaper);
    wchar_t current_wallpaper[MAX_PATH];

    while (1)
    {
        get_wallpaper(current_wallpaper);

        Sleep(1000);

        if (wcscmp(previous_wallpaper, current_wallpaper) != 0)
        {
            apply_them_tuff_themes();

            wcscpy(previous_wallpaper, current_wallpaper);
        }
    }
}