#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H


char* find_compiler();

int parse_error_line(const char* line, int* out_line, int* out_col, char* out_message, int msg_size);

char* run_diagnostics(const char* filepath);



#endif
