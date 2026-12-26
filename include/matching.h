#ifndef MATCHING
#define MATCHING
#include <vector.h>

vector* group_by_lines(vector* offsets, vector* input_text);
vector* invert_match(vector* lines, vector* input_text);
void label_line_numbers(vector* lines, vector* text);
#endif
