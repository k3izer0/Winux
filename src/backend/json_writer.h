#ifndef json_writer_c
#define json_writer_c

#include <stddef.h>

typedef struct
{
    const char *key;
    const char *value;

} ColorChanges;

void write_json_into_file(const char *path_of_application, const ColorChanges color_args[], size_t size_of_arr, const char *obj_name, const char *target_name, const char *name_key);

#endif