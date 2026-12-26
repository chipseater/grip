#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include <ctype.h> 
#include "string.h"
#include "vector.h"
#include "common.h"
#include "sv.h"

sv* sv_new(char* string, size_t length) {
  sv* new_sv = malloc(sizeof(sv));
  NULL_BUFFER_HANDLING(new_sv);
  new_sv->data = string;
  new_sv->length = length;
  new_sv->line = 0;
  return new_sv;
}

void sv_copy_stack(sv* src, sv* dest) {
  *dest = (sv){ .data = src->data, .length = src->length, .line = src->line };
}

void sv_print_with_offset(char* whole_text, sv* stringview) {
  if (stringview == NULL) return;
  if (stringview->line) printf("%ld:", stringview->line);
  if (whole_text) printf("%ld:", (size_t)(stringview->data - whole_text));
  printf("%.*s", (int)stringview->length, stringview->data);
}

void sv_print(sv* stringview) {
  sv_print_with_offset(NULL, stringview);
}

size_t count_char(sv* text, char c) {
  if (text == NULL || text->length == 0) return 0;
  char* ptr = text->data;
  size_t counter = 0;
  size_t remaining_length = text->length;
  while ((ptr = memchr(ptr + 1, c, remaining_length))) {
    remaining_length = (size_t)text->data - (size_t)ptr + 1 + text->length;
    counter++;
  }
  return counter;
}

sv* sv_capture_line(vector* text, size_t index) {
  int begin = (int)index;
  int end = (int)index;
  // Scan for the beginning of the line
  while (begin-- > 0) {
    if (text->items[begin] == '\n') break;
  }
  // Scan for the end of the line
  while (end++ < (int)text->length - 1) {
    if (text->items[end] == '\n') break;
  }
  // Trim the output
  return sv_new((char*)text->items + begin + 1, end - begin - 1);
}

vector* sv_split(sv* text, char sep) {
  if (text == NULL || text->length == 0) return NULL;
  vector* splitted = vect_new_with_capa(sv*, 256);
  sv* prev_slice = sv_new(text->data, text->length);
  sv* cur_slice;
  char* ptr = text->data;
  size_t remaining_length = text->length;
  vect_push(SV_PTR, splitted, prev_slice);
  while ((ptr = memchr(ptr+1, sep, remaining_length))) {
    remaining_length = (size_t)(text->data + text->length - 1) - (size_t)ptr;
    prev_slice->length -= remaining_length + 1;
    cur_slice = sv_new(ptr+1, remaining_length);
    vect_push(SV_PTR, splitted, cur_slice);
    prev_slice = cur_slice;
  }
  return splitted;
}

bool sv_compare_deep(sv* sv1, sv* sv2) {
  if (sv1->length != sv2->length) return false;
  for (size_t i = 0; i < sv1->length; i++) {
    if (sv1->data[i] != sv2->data[i]) return false;
  }
  return true;
}

bool sv_compare_deep_no_case(sv* sv1, sv* sv2) {
  if (sv1->length != sv2->length) return false;
  for (size_t i = 0; i < sv1->length; i++) {
    if (tolower(sv1->data[i]) != tolower(sv2->data[i])) return false;
  }
  return true;
}

bool sv_compare_shallow(sv* sv1, sv* sv2) {
  if (sv1 == NULL || sv2 == NULL) return false;
  return sv1->length == sv2->length && sv1->data == sv2->data;
}
