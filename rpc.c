#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "rpc.h"


char* rpc_read_message(void){
    char header_buffer[1024];
    int pos = 0;
    while(1){
        int ch = fgetc(stdin);
        if(ch == EOF) return NULL;
        
        header_buffer[pos] = ch;
        pos++;
        header_buffer[pos] = '\0';

        if(pos >= 4){
            if(header_buffer[pos-4] == '\r' &&
                header_buffer[pos-3] == '\n' &&
                header_buffer[pos-2] == '\r' &&
                header_buffer[pos-1] == '\n'){
                break;
            }
        } 
    
    }

    int content_length = 0;
    sscanf(header_buffer, "Content-Length: %d", &content_length);
    if(content_length == 0) return NULL;

    char* body = malloc(content_length+1);
    if(body == NULL) return NULL;

    fread(body, 1, content_length, stdin);
    body[content_length] = '\0';

    return body;
}

void rpc_write_message(const char* json){
    size_t length_of_json = strlen(json);
    printf("Content-Length: %zu\r\n\r\n", length_of_json);

    fputs(json, stdout);
    fflush(stdout);
    
}




























