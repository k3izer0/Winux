#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "run_matugen.h"
#include "theme_writer.h"
#include "init_logger.h"
#include "retrieve_colors.h"
#include "wallpaper_reader.h"

int user_args_cli_handling(itn argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--version") == 0)
    {
        printf(" made by k3izer0\n");
        printf("Winux version: 0.0.1");
        exit(0);
    }
}

int main()
{

    init_logger();

    wchar_t wallpaper_path[MAX_PATH];

    get_wallpaper(wallpaper_path);

    run_matugen(wallpaper_path);
    retrieve_colors();
    write_theme();

    write_into_oh_my_posh(oh_my_posh);
    write_into_terminal(terminal);
    write_into_tacky_borders(tacky_borders);

    return 0;
}
