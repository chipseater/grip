#ifndef REGEXP
#define REGEXP
#include <unistd.h>
#include "sv.h"

enum Type {
  EPSILON,
  LITERAL,
  ANY,
  UNION,
  CONCAT,
  KLSTAR,
};

typedef struct RegExp {
  enum Type type;
  union {
    struct {
      struct RegExp* lval;
      struct RegExp* rval;
    };
    char ch;
  } as;
} regexp;

struct Parser {
  char* text;
  size_t text_len;
  bool anchored_start;
  bool anchored_end;
  size_t index;
  bool err;
};

regexp* make_regexp_epsilon();
regexp* make_regexp_literal(char ch);
regexp* make_regexp(enum Type type, regexp* left, regexp* right);
bool look_for_char(struct Parser* p, char ch);
regexp* parse_top_level(struct Parser* p);
regexp* run_parser(struct Parser* p);
struct Parser* init_parser(char* text);
regexp* parse_regexp(struct Parser* parser);
regexp* copy_regexp_deep(regexp* r);
void free_regexp(regexp* r);
size_t regexp_size(regexp* r);
void print_regexp(regexp* r);
#endif
