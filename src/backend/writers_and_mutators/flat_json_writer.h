#ifndef FLAT_JSON_WRITER_H
#define FLAT_JSON_WRITER_H

#include <stddef.h>
#include "color_changes.h"

void write_json_into_file_flat(
    const char *path_of_application,
    const ColorChanges color_args[],
    size_t size_of_arr,
    const char *target_name);

#endif