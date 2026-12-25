#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <assert.h>
#include "reader.h"
#include "sv.h"
#include "bmh.h"
#include "options.h"
#include "common.h"

void print_char(char c) { printf("%c", c); }

#define SV_PTR sv*

int main(int argc, char* argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s [OPTION]... PATTERN [FILE]...\n", argv[0]);
    return 2;
  }
  reader* r;
  int status;
  fetch_options(argc, argv);
  if (options.version) { printf("grip 0.1\n"); return 0; }
  if (optind + 1 < argc) {
    r = init_reader(argv[optind + 1]);
  } else {
    r = init_reader(NULL);
  }
  if (r == NULL) return 2; // The file cannot be opened
  assert(optind < argc);
  vector* pattern = string_to_vect(argv[optind]);
  vector* file_buf = read_file(r);
  vector* offsets = find_pattern_bmh_offsets(
      pattern, file_buf, options.case_sensitive);
  vector* lines = group_by_lines(offsets, file_buf);
  status = 0;
  if (options.inversed) {
    vector* matches = invert_match(lines, file_buf);
    if (options.count) {
      printf("%ld\n", matches->length);
    } else {
      vect_print(SV_PTR, matches, sv_print, "\n");
    }
    vect_free_with_items(SV_PTR, matches, free);
    goto cleanup;
  }
  if (lines == NULL) {
    status = 1;
    goto cleanup;
  }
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
