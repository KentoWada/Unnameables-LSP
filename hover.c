#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "hover.h"

typedef struct {
    const char* keyword;
    const char* description;
} HoverEntry;

static HoverEntry hover_table[] = {
    {"func",      "Declares a function.\n\nSyntax: `func name(params):returntype { }`"},
    {"return",    "Returns a value from a function. All functions must explicitly return."},
    {"if",        "Conditional branch.\n\nSyntax: `if(condition) { }`"},
    {"elif",      "Additional conditional branch. Used instead of `else if`."},
    {"else",      "Fallback branch when no condition matched."},
    {"while",     "Loop that runs while condition is true.\n\nSyntax: `while(condition) { }`"},
    {"for",       "Loop with initializer, condition and increment.\n\nSyntax: `for(mut i32 i = 0; i < n; i++) { }`"},
    {"switch",    "Branches on the value of an expression. Each case breaks automatically."},
    {"case",      "A branch inside a switch statement."},
    {"default",   "Fallback branch inside a switch when no case matched."},
    {"break",     "Exits the current loop immediately."},
    {"continue",  "Skips the rest of the current loop iteration."},
    {"mut",       "Marks a variable as mutable — allows reassignment after declaration."},
    {"const",     "Declares a compile-time constant. Only scalar types supported."},
    {"heap",      "Places a variable on the heap. Memory is managed by the compiler's allocator."},
    {"ref",       "Declares a reference — an alias for another variable. Must bind to heap or global variables."},
    {"ptr",       "Declares a pointer.\n\nSyntax: `ptr i32 p -> addr x`"},
    {"addr",      "Takes the address of a variable. Equivalent to `&` in C."},
    {"deref",     "Dereferences a pointer. Equivalent to `*` in C."},
    {"arr",       "Declares an array.\n\nSyntax: `arr[size] type name` or `arr type name = [1, 2, 3]`"},
    {"auto",      "Infers the type from the initializer. An initializer is required."},
    {"persist",   "Marks a variable as persistent across calls."},
    {"volatile",  "Prevents the compiler from optimizing reads and writes to this variable."},
    {"export",    "Exposes a function, record, enum or component to external linkage."},
    {"import",    "Imports an external module."},
    {"link",      "Links against an external library."},
    {"seal",      "A function namespace. Groups related functions and prevents name collisions."},
    {"record",    "A named collection of fields with no methods. Equivalent to a struct."},
    {"component", "A record with methods, an optional init constructor and access to self."},
    {"enum",      "A scoped enumeration. Variants use `::` notation. Only integer types supported."},
    {"self",      "Refers to the current component instance inside a method."},
    {"init",      "Constructor for a component. Called when using `new ComponentName(...)`."},
    {"new",       "Instantiates a component that has an init constructor."},
    {"inject",    "Pulls all fields from a record directly into the component."},
    {"trace",     "Prints a value to stdout.\n\nSyntax: `trace value` or `trace \"label\", value`"},
    {"cast",      "Safe type cast between scalar types.\n\nSyntax: `cast<desttype>(value)`"},
    {"bitcast",   "Raw bit reinterpretation cast. Works on pointers and custom types.\n\nSyntax: `bitcast<desttype>(value)`"},
    {"unwrap",    "Extracts a value from a nullable type. Traps if value is null."},
    {"sizeof",    "Returns the size in bytes of a type or variable."},
    {"null",      "Represents the absence of a value. Only valid for nullable types marked with `?`."},
    {"true",      "Boolean true literal."},
    {"false",     "Boolean false literal."},
    {"void",      "Indicates a function returns nothing. Must be written explicitly: `:void`"},
    {"opaque",    "A typeless pointer — equivalent to `void*` in C. Cannot be dereferenced."},
    {"i8",        "8-bit signed integer type. Range: -128 to 127."},
    {"u8",        "8-bit unsigned integer type. Range: 0 to 255."},
    {"i16",       "16-bit signed integer type."},
    {"u16",       "16-bit unsigned integer type."},
    {"i32",       "32-bit signed integer type. Range: -2,147,483,648 to 2,147,483,647."},
    {"u32",       "32-bit unsigned integer type."},
    {"i64",       "64-bit signed integer type."},
    {"u64",       "64-bit unsigned integer type."},
    {"i128",      "128-bit signed integer type."},
    {"u128",      "128-bit unsigned integer type."},
    {"isize",     "Signed pointer-sized integer. Width depends on the target platform."},
    {"usize",     "Unsigned pointer-sized integer. Width depends on the target platform."},
    {"f32",       "32-bit floating point type."},
    {"f64",       "64-bit floating point type."},
    {"string",    "String type."},
    {"bool",      "Boolean type. Values: `true` or `false`."},
    {"char8",     "8-bit character type."},
    {"char16",    "16-bit character type."},
    {"char32",    "32-bit character type."},
    {NULL, NULL}
};

static const char* lookup_keyword(const char* word) {
    for (int i = 0; hover_table[i].keyword != NULL; i++) {
        if (strcmp(hover_table[i].keyword, word) == 0) {
            return hover_table[i].description;
        }
    }
    return NULL;
}

static int is_word_char(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

const char* get_hover_text(const char* uri, int line, int character) {
    /* strip file:// prefix from uri to get real path */
    const char* path = uri;
    if (strncmp(uri, "file://", 7) == 0) {
        path = uri + 7;
    }

    /* open the file */
    FILE* f = fopen(path, "r");
    if (f == NULL) return NULL;

    /* read line by line until we reach the target line */
    char line_buf[4096];
    int current_line = 0;
    char* found_line = NULL;

    while (fgets(line_buf, sizeof(line_buf), f)) {
        if (current_line == line) {
            found_line = line_buf;
            break;
        }
        current_line++;
    }

    fclose(f);

    if (found_line == NULL) return NULL;

    int len = (int)strlen(found_line);
    if (character >= len) return NULL;

    /* walk left to find word start */
    int start = character;
    while (start > 0 && is_word_char(found_line[start - 1])) {
        start--;
    }

    /* walk right to find word end */
    int end = character;
    while (end < len && is_word_char(found_line[end])) {
        end++;
    }

    if (end == start) return NULL;

    /* extract the word */
    int word_len = end - start;
    char word[256];
    if (word_len >= 256) return NULL;
    strncpy(word, found_line + start, word_len);
    word[word_len] = '\0';

    return lookup_keyword(word);
}
