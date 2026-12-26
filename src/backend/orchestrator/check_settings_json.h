#ifndef check_settings_json_h
#define check_settings_json_h
// macro:

#include "cJSON.h"

#define IS_APP_ENABLED(settings, app) \
    (cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(settings, app)))

cJSON *check_json_settings();

#endif
