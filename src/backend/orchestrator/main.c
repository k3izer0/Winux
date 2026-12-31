#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "run_matugen.h"
#include "theme_writer.h"
#include "init_logger.h"
#include "retrieve_colors.h"
#include "wallpaper_reader.h"
#include "wallpaper_watcher.h"
#include <windows.h>
#include "check_settings_json.h"

int user_args_cli_handling(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--version") == 0)
    {
        printf(" made by k3izer0\n");
        printf("Winux version: 0.0.1");
        exit(0);
    }

    if (argc == 2 && strcmp(argv[1], "--kill") == 0)
    {
        printf("winux killed successfully!");
        // needa kill winux process, does not work rn
        exit(0);
    }
}

void apply_them_tuff_themes()
{

    cJSON *setting = check_json_settings();

    if (setting == NULL)
    {
        log_error("Failed to load settings!");
        exit(1);
    }

    wchar_t wallpaper_path[MAX_PATH];

    get_wallpaper(wallpaper_path);

    run_matugen(wallpaper_path);
    retrieve_colors();
    write_theme();

    if (IS_APP_ENABLED(setting, "tacky_borders"))
    {
        write_into_tacky_borders(tacky_borders);
    }

    if (IS_APP_ENABLED(setting, "oh_my_posh"))
    {
        write_into_oh_my_posh(oh_my_posh);
    }

    if (IS_APP_ENABLED(setting, "terminal"))
    {
        write_into_terminal(terminal);
    }

    if (IS_APP_ENABLED(setting,"TerminalTrail"))
    {
        write_into_terminal_trail_path(terminal_trail_path);
    }

    char *localappdata = getenv("LOCALAPPDATA");

    char path[1024];

    snprintf(path, sizeof(path), "%s\\quickshell\\winbar\\config.json", localappdata);


    if (IS_APP_ENABLED(setting,"winbar")) {
        write_into_winbar(path);
    }

    cJSON_Delete(setting);
}

int main(int argc, char **argv)
{

    user_args_cli_handling(argc, argv);

    ShowWindow(GetConsoleWindow(), SW_HIDE);

    init_logger();

    wallpaper_watcher();

    return 0;
}
