#include <init_logger.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "cJSON.h"

cJSON *check_json_settings()
{
    FILE *settings_json = fopen("../configs/settings.json", "rb");

    if (settings_json == NULL)
    {
        log_error("the settings file could not be found !!");
        fclose(settings_json);
        exit(1);
    }

    fseek(settings_json, 0, SEEK_END);
    long size_of_json = ftell(settings_json);
    rewind(settings_json);

    char *buffer = malloc((size_t)size_of_json + 1);

    if (buffer == NULL)
    {
        log_error("failed to create the buffer!");
        fclose(settings_json);
        exit(1);
    }

    fread(buffer, 1, size_of_json, settings_json);
    log_info("buffer was created, read, and allocated to memory successfully!");
    buffer[size_of_json] = '\0';
    fclose(settings_json);

    cJSON *config = cJSON_Parse(buffer);

    if (config == NULL)
    {
        log_error("could not parse the buffer with cJSON");
        free(buffer);
        exit(1);
    }

    free(buffer);

    return config;
}