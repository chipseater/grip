#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include "common.h"
#include "bmh.h"
#include "vector.h"
#include "sv.h"

#define TABLE_SIZE 256

void make_skip_table(char table[TABLE_SIZE], vector* pattern) {
  char pattern_size = pattern->length;
  for (int i = 0; i < TABLE_SIZE; i++) {
    table[i] = pattern_size;
  }
  for (int i = pattern_size - 1; i > 0; i--) {
    table[(int)vect_at(char, pattern, pattern_size - i - 1)] = i;
  }
}

vector* find_pattern_bmh_offsets(vector* pattern,
    vector* input_text, bool is_case_sensitive) {
  char table[TABLE_SIZE];
  assert(pattern != NULL);
  make_skip_table(table, pattern);
  vector* offset_vect = vect_new(size_t);
  size_t pattern_size = pattern->length;
  size_t offset = 0;
  sv* pattern_sv = sv_new((char*)pattern->items, pattern_size);
  sv* input_text_sv = sv_new((char*)input_text->items, pattern_size);
  while (input_text->length - offset > pattern_size) {
    if ((is_case_sensitive
        && sv_compare_deep(pattern_sv, input_text_sv))
        || (!is_case_sensitive
        && sv_compare_deep_no_case(pattern_sv, input_text_sv)))
      vect_push(size_t, offset_vect, offset);
    char table_entry = vect_at(char, input_text, offset + pattern_size - 1);
    input_text_sv->data += table[(size_t)table_entry];
    offset += table[(size_t)table_entry];
  }
  free(pattern_sv);
  free(input_text_sv);
  return offset_vect;
}
