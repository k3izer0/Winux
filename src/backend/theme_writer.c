#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include <windows.h>
#include "retrieve_colors.h"
#include "json_writer.h"

typedef struct
{
    const char *name;
    const char *base;
    const char *rel_path;
} apps;

void write_theme()
{
    const char *home = getenv("USERPROFILE");
    const char *loc_app_data = getenv("LOCALAPPDATA");
    const char *roaming = getenv("APPDATA");

    apps app_conf[] = {
        {"Tacky Borders",
         "HOME",
         "\\.config\\tacky-borders\\config.yaml"},
        {"Cava",
         "HOME",
         "\\.config\\cava\\config"},
        {"Oh My Posh",
         "HOME",
         "\\catppuccin.omp.json"},
        {"Windows Terminal",
         "LOCAL",
         "\\Packages\\Microsoft.WindowsTerminal_8wekyb3d8bbwe\\LocalState\\settings.json"}};

    char tacky_borders[256];
    strcpy(tacky_borders, home);
    strcat(tacky_borders, app_conf[0].rel_path);

    char terminal[256];
    strcpy(terminal, loc_app_data);
    strcat(terminal, app_conf[3].rel_path);

    char cava[256];
    strcpy(cava, home);
    strcat(cava, app_conf[1].rel_path);

    char oh_my_posh[256];
    strcpy(oh_my_posh, home);
    strcat(oh_my_posh, app_conf[2].rel_path);
}