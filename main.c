#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rpc.h"
#include "handlers.h"
#include "cJSON.h"

int main(void){
    while(1){
        char* message = rpc_read_message();
        if(message==NULL) break;

        cJSON* root = cJSON_Parse(message);
        free(message);
        if(root==NULL) continue;

        cJSON* method = cJSON_GetObjectItem(root, "method");
        if(method==NULL){
            cJSON_Delete(root);
            continue;
        }

        cJSON* id = cJSON_GetObjectItem(root, "id");

        if(strcmp(method->valuestring, "initialize")==0){
            handle_initialize(id, root);
        } else if(strcmp(method->valuestring, "textDocument/hover")==0){
            handle_hover(id, root);
        } else if(strcmp(method->valuestring, "shutdown")==0){
            handle_shutdown(id);
        }

        cJSON_Delete(root);
    }

    return 0;
}
