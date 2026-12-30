#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <assert.h>
#include "regexp.h"
#include "automata.h"
// #include "matching.h"
// #include "options.h"
// #include "common.h"
// #include "reader.h"
// #include "bmh.h"
// #include "sv.h"

/* int main(int argc, char* argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s [OPTION]... PATTERN [FILE]...\n", argv[0]);
    return 2;
  }
  reader* r;
  int status = 0;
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
  if (options.inversed) {
    vector* inverted = invert_match(lines, file_buf);
    vect_free_with_items(SV_PTR, lines, free);
    lines = inverted;
  }
  if (lines == NULL) status = 1;
  if (options.line_nb) label_line_numbers(lines, file_buf);
  if (options.count) {
    printf("%ld\n", (lines ? lines->length : 0));
  } else {
    if (options.offset)
      vect_print_1_arg(SV_PTR, lines, sv_print_with_offset, "\n",
                      (char*)file_buf->items);
    else
      vect_print(SV_PTR, lines, sv_print, "\n");
  }
  vect_free_with_items(SV_PTR, lines, free);
  vect_free(offsets);
  vect_free(pattern);
  free_reader(r);
  return status;
} */

int main() {
  char* text = "(a|)*b";
  printf("%s\n", text);
  struct Parser parser;
  parser = (struct Parser){
    .text = text, .text_len = strlen(text), .index = 0, .err = 0
  };
  regexp* r = parse_top_level(&parser);
  if (r && !parser.err) {
    print_regexp(r);
    printf("\n");
    automaton* a = init_automaton(5000);
    regexp_to_automaton(a, r);
    char* test_string = "a";
    if (accepting(a, a->initial, test_string))
      printf("%s accepted\n", test_string);
    else printf("%s refused\n", test_string);
    destroy_automaton(a);
    free_regexp(r);
  }
  return 0;
}
