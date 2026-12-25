#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include "common.h"
#include "bmh.h"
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

vector* group_by_lines(vector* offsets, vector* input_text) {
  if (offsets == NULL || input_text == NULL) return NULL;
  if (offsets->length == 0 || input_text->length == 0) return NULL;
  vector* lines = vect_new(SV_PTR);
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

vector* invert_match(vector* lines, vector* input_text) {
  sv* input_text_sv = sv_new((char*)input_text->items, input_text->length);
  vector* splitted_text = sv_split(input_text_sv, '\n');
  if (lines == NULL) {
    free(input_text_sv);
    return splitted_text;
  }
  vector* inverted = vect_new(sv*);
  size_t match_index = 0;
  for (size_t i = 0; i < splitted_text->length; i++) {
    sv* current_line = vect_at(SV_PTR, splitted_text, i);
    sv* current_match = vect_at(SV_PTR, lines, match_index);
    if (!sv_compare_shallow(current_match, current_line)) {
      vect_push(SV_PTR, inverted, current_line);
    } else {
      // The match line is skipped as it is found
      free(current_line);
      match_index = MIN(match_index + 1, lines->length - 1);
    }
  }
  free(input_text_sv);
  vect_free(splitted_text);
  return inverted;
}

void label_line_numbers(vector* lines, vector* text) {
  if (lines == NULL || lines->length == 0) return;
  sv* current;
  sv* next;
  sv* first_line = vect_at(SV_PTR, lines, 0);
  size_t inter_length = (size_t)first_line->data - (size_t)text->items;
  sv* inter = sv_new((char*)text->items, inter_length);
  first_line->line = count_char(inter, '\n') + 1;
  for (size_t i = 0; i < lines->length - 1; i++) {
    current = vect_at(SV_PTR, lines, i);
    next = vect_at(SV_PTR, lines, i + 1);
    inter->data = current->data;
    inter->length = (size_t)next->data - (size_t)current->data;
    next->line = current->line + count_char(inter, '\n');
  }
  free(inter);
}
