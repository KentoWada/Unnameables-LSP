#ifndef HANDLERS_H
#define HANDLERS_H
#include "cJSON.h"

void handle_initialize(cJSON* id, cJSON* root);
void handle_hover(cJSON* id, cJSON* root);
void handle_shutdown(cJSON* id);

#endif
