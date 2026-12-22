#ifndef flat_json_writer_c
#define flat_json_writer_c

#include <stddef.h>
#include "color_changes.h"

void write_json_into_file(
    const char *path_of_application,
    const ColorChanges color_args[],
    size_t size_of_arr,
    const char *target_name);

#endif