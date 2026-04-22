#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "rpc.h"
#include "handlers.h"

const char* get_hover_text(const char* uri, int line, int character);


void handle_initialize(cJSON* id, cJSON* root){
    (void)root;
    cJSON* response = cJSON_CreateObject();
    cJSON_AddStringToObject(response, "jsonrpc", "2.0");
    cJSON_AddItemToObject(response, "id", cJSON_Duplicate(id, 1));

    cJSON* result = cJSON_CreateObject();
    cJSON_AddItemToObject(response, "result", result);
    cJSON_AddBoolToObject(result, "hoverProvider", 1);
    cJSON_AddNumberToObject(result, "textDocumentSync", 1);

    char* json_string = cJSON_PrintUnformatted(response);
    rpc_write_message(json_string);

    free(json_string);
    cJSON_Delete(response);
}

void handle_shutdown(cJSON* id) {
    cJSON* response = cJSON_CreateObject();
    cJSON_AddStringToObject(response, "jsonrpc", "2.0");
    cJSON_AddItemToObject(response, "id", cJSON_Duplicate(id, 1));
    cJSON_AddNullToObject(response, "result");
    char* json_string = cJSON_PrintUnformatted(response);
    rpc_write_message(json_string);
    free(json_string);
    cJSON_Delete(response);
}

void handle_hover(cJSON* id, cJSON* root) {
    cJSON* params = cJSON_GetObjectItem(root, "params");
    cJSON* text_document = cJSON_GetObjectItem(params, "textDocument");
    cJSON* uri = cJSON_GetObjectItem(text_document, "uri");
    cJSON* position = cJSON_GetObjectItem(params, "position");
    cJSON* line = cJSON_GetObjectItem(position, "line");
    cJSON* character = cJSON_GetObjectItem(position, "character");

    const char* hover_text = get_hover_text(
        uri->valuestring,
        (int)line->valuedouble,
        (int)character->valuedouble
    );

    cJSON* response = cJSON_CreateObject();
    cJSON_AddStringToObject(response, "jsonrpc", "2.0");
    cJSON_AddItemToObject(response, "id", cJSON_Duplicate(id, 1));

    if (hover_text != NULL) {
        cJSON* result = cJSON_CreateObject();
        cJSON* contents = cJSON_CreateObject();
        cJSON_AddStringToObject(contents, "kind", "markdown");
        cJSON_AddStringToObject(contents, "value", hover_text);
        cJSON_AddItemToObject(result, "contents", contents);
        cJSON_AddItemToObject(response, "result", result);
    } else {
        cJSON_AddNullToObject(response, "result");
    }

    char* json_string = cJSON_PrintUnformatted(response);
    rpc_write_message(json_string);
    free(json_string);
    cJSON_Delete(response);
}
