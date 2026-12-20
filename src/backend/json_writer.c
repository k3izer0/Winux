#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "json_writer.h"
#include "retrieve_colors.h"

void write_json_into_file(const char *path_of_application, const ColorChanges color_args[], size_t size_of_arr)
{
    FILE *file = fopen(path_of_application, "r");

    if (file == NULL)
    {
        exit(1);
    }

    // calc size of the json file

    fseek(file, 0, SEEK_END);
    long size_of_json = ftell(file);
    rewind(file);

    if (size_of_json < 0)
    {
        // needa debug msg here later
        fclose(file);
        exit(1);
    }

    // creating bufferr & allocating enough memory & reading to memory

    char *buffer = malloc((size_t)size_of_json + 1);

    if (buffer == NULL)
    {
        // needa debug msg here later
        exit(1);
    }
    size_t verify = fread(buffer, 1, (size_t)size_of_json, file);

    if (verify != (size_t)size_of_json)
    {
        // needa debug msg here later
        free(buffer);
        fclose(file);
        exit(1);
    }
    buffer[verify] = '\0';
    fclose(file);

    cJSON *json = cJSON_Parse(buffer);

    if (json == NULL)
    {
        // needa debug msg here later
        free(buffer);
        exit(1);
    }

    for (size_t i = 0; i < size_of_arr; i++)
    {
        cJSON *new_value = cJSON_CreateString(color_args[i].value);

        if (new_value == NULL)
        {
            // needa debug msg here later
            cJSON_Delete(new_value);
            cJSON_Delete(json);
            free(buffer);
            exit(1);
        }

        if (!cJSON_ReplaceItemInObjectCaseSensitive(
                json,
                color_args[i].key,
                new_value))
        {
            // needa debug msg here later
            cJSON_Delete(new_value);
            cJSON_Delete(json);
            free(buffer);
            exit(1);
        }
    }
}