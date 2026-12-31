#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include <windows.h>
#include "retrieve_colors.h"
#include "json_writer.h"
#include "flat_json_writer.h"
#include "color_changes.h"
#include "init_logger.h"
#include "yaml_writer_shared_lib.h"

typedef struct
{
    const char *name;
    const char *base;
    const char *rel_path;
} apps;

char terminal_trail_path[512];
char tacky_borders[512];
char terminal[512];
char cava[512];
char oh_my_posh[512];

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
    {"text", background},
    {"wight", on_surface}
    
    };

    int size = sizeof(omp_colors) / sizeof(omp_colors[0]);

    write_json_into_file_flat(
        path_of_json,
        omp_colors,
        size,
        "palette");
}

void write_into_winbar (char path_to_json[]) 

{

    ColorChanges winbar[] = {
    {"workspace_dots", outline},
    {"workspace_indicator", primary},
    {"icons", on_surface},
    {"background", surface_container_lowest},
    {"second_background", surface_container_low},
    {"muted", on_surface_variant}
    };

    int size = sizeof(winbar) / sizeof(winbar[0]);

    write_json_into_file_flat (
        path_to_json,
        winbar,
        size,
        "scheme"
    );
}

void write_into_tacky_borders(char path_of_tacky[])
{
    winuxColors tacky_color[] = {
        {"global.active_color.colors.0", secondary},
        {"global.active_color.colors.1", secondary},
        {"global.inactive_color.colors.0", outline},
        {"global.inactive_color.colors.1", outline}};

    int size = sizeof(tacky_color) / sizeof(tacky_color[0]);

    yaml_mutator(path_of_tacky, tacky_color, size);
}

void write_into_terminal_trail_path(char path_to_json[]) 
{
    ColorChanges terminal_trail_colors[] = {
    {"background", background},
    {"foreground", on_surface},
    {"cursorColor", primary},
    {"selectionBackground", on_surface_variant},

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
    {"brightWhite", on_surface}
    };

    size_t size = sizeof(terminal_trail_colors)/sizeof(terminal_trail_colors[0]);

    write_json_into_file(path_to_json, terminal_trail_colors, size, "Winux", "schemes", "name");


}

void write_theme()
{

    log_debug("write_theme() was called");

    const char *home = getenv("USERPROFILE");
    const char *loc_app_data = getenv("LOCALAPPDATA");
    const char *roaming = getenv("APPDATA");

    if (home == NULL)
    {
        log_error("USERPROFILE environment variable is not set");
        return;
    }

    if (loc_app_data == NULL)
    {
        log_error("LOCALAPPDATA environment variable is not set");
        return;
    }

    if (roaming == NULL)
    {
        log_error("APPDATA environment variable is not set");
        return;
    }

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

    snprintf(tacky_borders, sizeof(tacky_borders), "%s%s", home, app_conf[0].rel_path);

    snprintf(terminal, sizeof(terminal), "%s%s", loc_app_data, app_conf[3].rel_path);

    snprintf(cava, sizeof(cava), "%s%s", home, app_conf[1].rel_path);

    snprintf(oh_my_posh, sizeof(oh_my_posh), "%s%s", home, app_conf[2].rel_path);

    snprintf(terminal_trail_path, sizeof(terminal_trail_path), "%s\\Packages\\TerminalTrail_7qg7a53q3m1ay\\LocalState\\settings.json", loc_app_data);

    log_debug("Finished constructing paths");

    log_debug("Tacky Borders path: %s", tacky_borders);
    log_debug("Terminal path: %s", terminal);
    log_debug("Cava path: %s", cava);
    log_debug("Oh My Posh path: %s", oh_my_posh);
}
