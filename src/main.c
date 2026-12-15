char* optstring = "ic";

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include "reader.h"
#include "sv.h"
#include "bmh.h"
#include "options.h"

#define SV_PTR sv*

int main(int argc, char* argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s [OPTION]... PATTERN [FILE]...\n", argv[0]);
    return 2;
  }
  reader* r;
  int status;
  fetch_options(argc, argv);
  if (optind + 1 < argc) {
    r = init_reader(argv[optind + 1]);
  } else {
    r = init_reader(NULL);
  }
  if (r == NULL) return 2; // The file cannot be opened
  vector* pattern = string_to_vect(argv[optind]);
  vector* file_buf_vect = read_file(r);
  vector* offsets = find_pattern_bmh_offsets(
      pattern, file_buf_vect, options.case_sensitive);
  vector* lines = group_by_lines(offsets, file_buf_vect);
  if (lines == NULL) {
    status = 1;
    goto cleanup;
  }
  status = 0;
  if (options.count) {
    printf("%ld\n", lines->length);
  } else {
    vect_print(SV_PTR, lines, sv_print, "\n");
  }
cleanup:
  vect_free_with_items(SV_PTR, lines, free);
  vect_free(offsets);
  vect_free(pattern);
  free_reader(r);
  return status;
}

