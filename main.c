#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include "reader.h"
#include "sv.h"
#include "bmh.h"

#define SV_PTR sv*

int main(void) {
  reader* r = init_reader("bmh.c");
  vector* file_buf_vect = read_file(r);
  vector* pattern = string_to_vect("e");
  vector* offsets = find_pattern_bmh_offsets(
      pattern, file_buf_vect, true);
  vector* lines = group_by_lines(offsets, file_buf_vect);
  vect_print(SV_PTR, lines, sv_print, "");
  vect_free(offsets);
  vect_free(pattern);
  vect_free_with_items(SV_PTR, lines, free);
  free_reader(r);
  return 0;
}

