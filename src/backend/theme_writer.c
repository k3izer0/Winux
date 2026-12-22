#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include <windows.h>
#include "retrieve_colors.h"
#include "json_writer.h"
#include "flat_json_writer.h"
#include "color_changes.h"

typedef struct
{
    const char *name;
    const char *base;
    const char *rel_path;
} apps;

char tacky_borders[256];
char terminal[256];
char cava[256];
char oh_my_posh[256];

void write_into_terminal(char path_of_json[])
{
    ColorChanges terminal_colors[] = {
        {"background", background},
        {"foreground", on_surface},

        {"black", surface},
        {"red", error},
        {"green", secondary},
        {"yellow", tertiary},
        {"blue", primary},
        {"purple", primary_container},
        {"cyan", secondary},
        {"white", on_surface},

        {"brightBlack", outline},
        {"brightRed", error},
        {"brightGreen", secondary},
        {"brightYellow", tertiary},
        {"brightBlue", primary},
        {"brightPurple", primary_container},
        {"brightCyan", on_surface_variant},
        {"brightWhite", on_surface}};

    int size = sizeof(terminal_colors) / sizeof(terminal_colors[0]);

    write_json_into_file(path_of_json, terminal_colors, size, "Winux", "schemes", "name");
}

void write_into_oh_my_posh(char path_of_json[])
{
    ColorChanges omp_colors[] = {
        {"os", on_surface},
        {"pink", tertiary},
        {"lavender", primary_container},
        {"blue", primary},
        {"wight", on_surface},
        {"text", background}};

    int size = sizeof(omp_colors) / sizeof(omp_colors[0]);

    write_json_into_file_flat(
        path_of_json,
        omp_colors,
        sizeof(omp_colors) / sizeof(omp_colors[0]),
        "palette");
}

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

    tacky_borders[256];
    strcpy(tacky_borders, home);
    strcat(tacky_borders, app_conf[0].rel_path);

    terminal[256];
    strcpy(terminal, loc_app_data);
    strcat(terminal, app_conf[3].rel_path);

    cava[256];
    strcpy(cava, home);
    strcat(cava, app_conf[1].rel_path);

    oh_my_posh[256];
    strcpy(oh_my_posh, home);
    strcat(oh_my_posh, app_conf[2].rel_path);
}