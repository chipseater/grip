#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include "reader.h"
#include "sv.h"
#include "bmh.h"

#define SV_PTR sv*

int main(int argc, char* argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s [OPTION]... PATTERN [FILE]...\n", argv[0]);
    return 1;
  }
  reader* r;
  int status;
  if (optind + 1 < argc) {
    r = init_reader(argv[optind + 1]);
  } else {
    r = init_reader(NULL);
  }
  vector* pattern = string_to_vect(argv[optind]);
  vector* file_buf_vect = read_file(r);
  vector* offsets = find_pattern_bmh_offsets(
      pattern, file_buf_vect, true);
  vector* lines = group_by_lines(offsets, file_buf_vect);
  if (lines == NULL) {
    status = 1;
    goto cleanup;
  }
  status = 0;
  vect_print(SV_PTR, lines, sv_print, "\n");
cleanup:
  vect_free_with_items(SV_PTR, lines, free);
  vect_free(offsets);
  vect_free(pattern);
  free_reader(r);
  return status;
}

