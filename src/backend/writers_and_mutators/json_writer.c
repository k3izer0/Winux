/*@author: k3izer0

LICENSE: MIT (read the license terms on github)

this file changes the json values. It is re-useable, and I can tell it which values to change
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "json_writer.h"
#include "retrieve_colors.h"
#include "init_logger.h"
#define FAIL EOF

void write_json_into_file(const char *path_of_application, const ColorChanges color_args[], size_t size_of_arr, const char *obj_name, const char *target_name, const char *name_key)
{

    init_logger();

    FILE *file = fopen(path_of_application, "rb");

    if (file == NULL)
    {
        log_error("Json file could not be opened");
        log_debug("wrong path_to_file maybe");
        exit(1);
    }

    // calc size of the json file

    log_info("calculating size of the json file");

    fseek(file, 0, SEEK_END);
    long size_of_json = ftell(file);
    rewind(file);

    if (size_of_json < 0)
    {
        log_error("failed to seek to the end of the json file");
        log_debug("Perhebs an I/O erro or file does not support seeking (less likely)");
        fclose(file);
        exit(1);
    }

    log_info("creating buffer and allocating enough memory");
    // creating bufferr & allocating enough memory & reading to memory

    char *buffer = malloc((size_t)size_of_json + 1);

    if (buffer == NULL)
    {
        log_error("failed to create buffer");
        log_debug("Buffer points to NULL");
        fclose(file);
        exit(1);
    }
    size_t verify = fread(buffer, 1, (size_t)size_of_json, file);

    if (verify != (size_t)size_of_json)
    {
        log_error("failed to allocate enough memory for buffer");
        free(buffer);
        fclose(file);
        exit(1);
    }
    buffer[verify] = '\0';
    fclose(file);

    cJSON *json = cJSON_Parse(buffer);

    if (json == NULL)
    {
        log_error("failed to create cJSON object json");
        log_debug("cJSON object 'json' points to NULL");
        free(buffer);
        exit(1);
    }

    cJSON *desired_scheme = NULL;
    cJSON *target_scheme = cJSON_GetObjectItemCaseSensitive(json, target_name);
    int size_of_the_array = cJSON_GetArraySize(target_scheme);

    for (int i = 0; i < size_of_the_array; i++)
    {
        cJSON *schemes = cJSON_GetArrayItem(target_scheme, i);
        cJSON *scheme_name = cJSON_GetObjectItemCaseSensitive(schemes, name_key);

        if (strcmp(scheme_name->valuestring, obj_name) == 0)
        {
            desired_scheme = schemes;
            break;
        }

        // needa add error handling here later on.
    }

    for (size_t i = 0; i < size_of_arr; i++)
    {
        cJSON *new_value = cJSON_CreateString(color_args[i].value);

        if (new_value == NULL)
        {
            log_error("Failed to create JSON string for color_args[%zu]", i);
            cJSON_Delete(new_value);
            cJSON_Delete(json);
            free(buffer);
            exit(1);
        }

        if (!cJSON_ReplaceItemInObjectCaseSensitive(
                desired_scheme,
                color_args[i].key,
                new_value))
        {
            log_error("Failed to replace JSON item '%s' in desired_scheme (index %zu)", color_args[i].key, i);
            cJSON_Delete(new_value);
            cJSON_Delete(json);
            free(buffer);
            exit(1);
        }
    }

    // writing the modified version now

    char *json_updated = cJSON_Print(json);

    if (json_updated == NULL)
    {
        log_error("Failed to serialize JSON object");
        log_debug("possible malloc failure");
        cJSON_Delete(json);
        free(buffer);
        exit(1);
    }

    FILE *output = fopen(path_of_application, "wb");

    if (output == NULL)
    {
        log_error("Failed to open output file '%s': %s", path_of_application, strerror(errno));
        cJSON_Delete(json);
        free(buffer);
        exit(1);
    }

    if (fputs(json_updated, output) == FAIL)
    {
        log_error("Failed to write updated JSON to '%s': %s", path_of_application, strerror(errno));
        fclose(output);
        free(json_updated);
        cJSON_Delete(json);
        free(buffer);
        exit(1);
    }

    fclose(output);
    free(json_updated);
    cJSON_Delete(json);
    free(buffer);

    // inshallah shi works now
}