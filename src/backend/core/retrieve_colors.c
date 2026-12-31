#include <stdio.h>
#include <stdlib.h>
#include "cJSON.h"
#include <string.h>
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

char background[16];
char surface[16];
char surface_container[16];

char surface_container_lowest[16];
char surface_container_low[16];

char on_surface[16];
char on_surface_variant[16];

char primary[16];
char on_primary[16];
char primary_container[16];
char on_primary_container[16];

char secondary[16];
char tertiary[16];

char error[16];

char outline[16];
char outline_variant[16];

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

    if (root == NULL)
    {
        log_error("cJSON object 'root' points to NULL");
        cJSON_Delete(root);
        free(buffer);
        exit(1);
    }

    log_info("Getting colors from color.json");

    strcpy(background, GET_COLOR("background"));
    strcpy(surface, GET_COLOR("surface"));
    strcpy(surface_container, GET_COLOR("surface_container"));

    strcpy(on_surface, GET_COLOR("on_surface"));
    strcpy(on_surface_variant, GET_COLOR("on_surface_variant"));

    strcpy(primary, GET_COLOR("primary"));
    strcpy(on_primary, GET_COLOR("on_primary"));
    strcpy(primary_container, GET_COLOR("primary_container"));
    strcpy(on_primary_container, GET_COLOR("on_primary_container"));

    strcpy(secondary, GET_COLOR("secondary"));
    strcpy(tertiary, GET_COLOR("tertiary"));

    strcpy(error, GET_COLOR("error"));

    strcpy(outline, GET_COLOR("outline"));
    strcpy(outline_variant, GET_COLOR("outline_variant"));

    strcpy(surface_container_lowest, GET_COLOR("surface_container_lowest"));
    strcpy(surface_container_low, GET_COLOR("surface_container_low"));

    // need proper error handling here later on

    cJSON_Delete(root);
    free(buffer);
}