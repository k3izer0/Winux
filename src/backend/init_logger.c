#include "log.h"
#include "stdio.h"

static FILE *debug_txt = NULL;

void init_logger()
{
    debug_txt = fopen("debug.txt", "a");

    if (debug_txt == NULL)
    {
        return;
    }

    log_add_fp(debug_txt, LOG_DEBUG);
    log_set_level(LOG_DEBUG);
}