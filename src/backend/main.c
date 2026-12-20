#include <stdio.h>
#include "run_matugen.h"
#include "wallpaper_reader.h"
int main()
{
    wchar_t wallpaper_path_getter[MAX_PATH];
    get_wallpaper(wallpaper_path_getter);
    run_matugen(wallpaper_path_getter);

    return 0;
}