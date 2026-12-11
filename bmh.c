#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "sv.h"
#include "vector.h"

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

#define SV_PTR sv* // this is to not confuse treesitter
vector* group_by_lines(vector* offsets, vector* input_text) {
  if (offsets == NULL || input_text == NULL) return NULL;
  vector* lines = vect_new(sv*);
  sv* first_line = sv_capture_line(input_text, vect_at(size_t, offsets, 0));
  vect_push(SV_PTR, lines, first_line);
  for (size_t i = 1; i < offsets->length; i++) {
    size_t current_offset = vect_at(size_t, offsets, i);
    sv* current_line = vect_at(sv*, lines, lines->length - 1);
    sv* offset_line = sv_capture_line(input_text, current_offset);
    if (!sv_compare_shallow(offset_line, current_line)) {
      vect_push(SV_PTR, lines, offset_line);
    } else {
      free(offset_line);
    }
  }
  return lines;
}

/*
intDynArray* find_all_patterns(char table[TABLE_SIZE],
                                char* pattern,
                                int pattern_size,
                                char* input_text,
                                int input_text_size,
                                bool is_case_sensitive) {
  intDynArray* occurences = new_intDynArray();
  int occurence = find_pattern_bmh(table, pattern, pattern_size,
    input_text, input_text_size, is_case_sensitive);
  int offset = 0;
  while (occurence >= 0) {
    push_to_intDynArray(occurences, occurence + offset);
    offset += occurence + pattern_size;
    occurence = find_pattern_bmh(
      table, pattern, pattern_size, input_text + offset,
      input_text_size - offset, is_case_sensitive);
  }
  return occurences;
}
*/
