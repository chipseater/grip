#ifndef SV
#define SV
#include <stdbool.h>
#include "vector.h"

#define SV_PTR sv*

struct StringView {
  char* data;
  size_t length;
  size_t line; // Relevant only for a line SV, garbage otherwise
};

typedef struct StringView sv;

sv* sv_new(char* string, size_t length);
void sv_copy_stack(sv* src, sv* dist);
void sv_print_with_offset(char* whole_text, sv* stringview);
void sv_print(sv* stringview);
size_t count_char(sv* text, char c);
sv* sv_capture_line(vector* text, size_t index);
vector* sv_split(sv* text, char sep);
bool sv_compare_deep(sv* sv1, sv* sv2);
bool sv_compare_deep_no_case(sv* sv1, sv* sv2);
bool sv_compare_shallow(sv* sv1, sv* sv2);
vector* group_by_lines(vector* offsets, vector* input_text);
#endif
