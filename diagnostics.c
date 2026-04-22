#include <stdio.h>
#include <stdlib.h>
#include "cJSON.h"
#include <unistd.h>
#include "diagnostics.h"


char* find_compiler(){
    char* path = getenv("UNN_COMPILER");
    if(path != NULL) return path;

    if(access("/usr/local/bin/unnc", X_OK)==0) return "/usr/local/bin/unnc";
    if(access("/usr/bin/unnc", X_OK)==0) return "/usr/bin/unnc";

    return NULL;
}

int parse_error_line(const char* line, int* out_line, int* out_col, char* out_message, int msg_size){
    if(line[0]=='['){
        char format[64];
        snprintf(format, sizeof(format), "[%%*[^]]] %%*[^:]:%%d:%%d %%%d[^\n]", msg_size - 1);
        int result = sscanf(line, format, out_line, out_col, out_message);
        if(result==3) return 1;
        return 0;
    }

    return 0;
}

char* run_diagnostics(const char* filepath){
    char* compiler_path = find_compiler();
    if(compiler_path == NULL) return NULL;

    char command[1024];
    snprintf(command, sizeof(command), "%s -check %s", compiler_path, filepath);
    FILE* pipe = popen(command, "r");
    if(pipe==NULL) return NULL;

    char line[256];


    cJSON* diagnostics = cJSON_CreateArray();
    while(fgets(line, sizeof(line), pipe)){
        int out_line, out_col;
        char out_message[512];

        if(parse_error_line(line, &out_line, &out_col, out_message, 512)){
             cJSON* diagnostic = cJSON_CreateObject();
             cJSON* range = cJSON_CreateObject();
             cJSON* start = cJSON_CreateObject();
             cJSON* end = cJSON_CreateObject();

             cJSON_AddNumberToObject(start, "line", out_line-1);
             cJSON_AddNumberToObject(start, "character", out_col-1);
             cJSON_AddNumberToObject(end, "line", out_line-1);
             cJSON_AddNumberToObject(end, "character", out_col-1);

             cJSON_AddItemToObject(range, "start", start);
             cJSON_AddItemToObject(range, "end", end);
             cJSON_AddItemToObject(diagnostic, "range", range);
             cJSON_AddItemToObject(diagnostic, "severity", 1);

        }
    }

}

