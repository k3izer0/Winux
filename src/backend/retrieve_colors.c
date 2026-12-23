#include <stdio.h>
#include <stdlib.h>
#include "cJSON.h"
#include "run_matugen.h"
#include "wallpaper_reader.h"
#include "init_logger.h"

// macro:
#define GET_COLOR(name)                                                  \
    cJSON_GetObjectItemCaseSensitive(                                    \
        cJSON_GetObjectItemCaseSensitive(                                \
            cJSON_GetObjectItemCaseSensitive(                            \
                cJSON_GetObjectItemCaseSensitive(root, "colors"), name), \
            "dark"),                                                     \
        "color")                                                         \
        ->valuestring

const char *background;
const char *surface;
const char *surface_container;

const char *on_surface;
const char *on_surface_variant;

const char *primary;
const char *on_primary;
const char *primary_container;
const char *on_primary_container;

const char *secondary;
const char *tertiary;

const char *error;

const char *outline;
const char *outline_variant;

void retrieve_colors()
{

    init_logger();

    FILE *file = fopen("colors.json", "rb");

    if (file == NULL)
    {
        log_error("color.json was not found!");
        log_debug("perhabs ccolors.json was not created by the programm!");
        exit(1);
    }

    fseek(file, 0, SEEK_END); // calculating the size fo the colors.json file
    long size = ftell(file);
    rewind(file);

    if (file < 0)
    {
        log_error("failed to seek to the end of colors.json");
        log_debug("possible reasons: I/O error; File does not support seeking (less likely)");
        fclose(file);
        exit(1);
    }

    char *buffer = malloc((size_t)size + 1); // creating buffere and allocating enough memory

    if (buffer == NULL)
    {
        log_error("failed to create buffer");
        log_debug("Buffer points to NULL");
        fclose(file);
        exit(1);
    }
    size_t verify = fread(buffer, 1, (size_t)size, file);

    if (verify != (size_t)size)
    {
        log_error("Failed to allocate memory for colors.json (requested %ld bytes)", size + 1);
        fclose(file); // closing the file
        free(buffer); // free buffer
        exit(1);
    }

    fclose(file); // closing the file because I will use the buffer

    buffer[verify] = '\0';

    // using cJSON now to get sum colors

    cJSON *root = cJSON_Parse(buffer);

    log_info("Getting colors from color.json");

    background = GET_COLOR("background");
    surface = GET_COLOR("surface");
    surface_container = GET_COLOR("surface_container");

    on_surface = GET_COLOR("on_surface");
    on_surface_variant = GET_COLOR("on_surface_variant");

    primary = GET_COLOR("primary");
    on_primary = GET_COLOR("on_primary");
    primary_container = GET_COLOR("primary_container");
    on_primary_container = GET_COLOR("on_primary_container");

    secondary = GET_COLOR("secondary");
    tertiary = GET_COLOR("tertiary");

    error = GET_COLOR("error");

    outline = GET_COLOR("outline");
    outline_variant = GET_COLOR("outline_variant");

    cJSON_Delete(root);
}