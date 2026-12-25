#ifndef BMH
#define BMH
#include <stdbool.h>
#include <vector.h>
#define TABLE_SIZE 256

void make_skip_table(char table[TABLE_SIZE], vector* pattern);
vector* find_pattern_bmh_offsets(vector* pattern,
                                 vector* input_text,
                                 bool is_case_sensitive);
vector* invert_match(vector* offsets, vector* input_text);
void label_line_numbers(vector* lines, vector* text);
#endif
