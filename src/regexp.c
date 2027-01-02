#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <assert.h>
#include "string.h"
#include "regexp.h"

regexp* make_regexp_epsilon() {
  regexp* new_regexp = malloc(sizeof(regexp));
  new_regexp->type = EPSILON;
  new_regexp->as.ch = '\0';
  return new_regexp;
}

regexp* make_regexp_any() {
  regexp* new_regexp = malloc(sizeof(regexp));
  new_regexp->type = ANY;
  new_regexp->as.ch = '\0';
  return new_regexp;
}

regexp* make_regexp_literal(char ch) {
  regexp* new_regexp = malloc(sizeof(regexp));
  new_regexp->type = LITERAL;
  new_regexp->as.ch = ch;
  return new_regexp;
}

regexp* make_regexp(enum Type type, regexp* left, regexp* right) {
  if (type == KLSTAR) assert(right == NULL);
  regexp* new_regexp = malloc(sizeof(regexp));
  new_regexp->type = type;
  new_regexp->as.lval = left;
  new_regexp->as.rval = right;
  return new_regexp;
}

regexp* copy_regexp_deep(regexp* r) {
  regexp* new_regexp = malloc(sizeof(regexp));
  new_regexp->type = r->type;
  switch (r->type) {
    case SET:
      new_regexp->as.inverted = r->as.inverted;
      new_regexp->as.items = vect_deep_copy(r->as.items);
      break;
    case UNION:
    case CONCAT:
      new_regexp->as.rval = copy_regexp_deep(r->as.rval); // fallthrough
    case KLSTAR:
      new_regexp->as.lval = copy_regexp_deep(r->as.lval); break;
    default: new_regexp->as.ch = r->as.ch;
  }
  return new_regexp;
}

void free_regexp(regexp* r) {
  switch (r->type) {
    case SET:
      vect_free(r->as.items);
      break;
    case UNION:
    case CONCAT:
      free_regexp(r->as.rval); // fallthrough
    case KLSTAR:
      free_regexp(r->as.lval); // fallthrough
    default:
  }
  free(r);
}

void print_set_item(setitem* item) {
  switch (item->type) {
    case RANGE:
      printf("%c", item->as.element);
      break;
    case ELEMENT:
      printf("%c", item->as.range.lo);
      printf("%c", item->as.range.hi);
      break;
  }
}

void print_regexp(regexp* r) {
  assert(r != NULL);
  switch (r->type) {
    case SET:
      printf("[");
      if (r->as.inverted) printf("^");
      vect_print(SET_ITEM_PTR, r->as.items, print_set_item, "");
      printf("]");
      break;
    case EPSILON:
      printf("ε");
      break;
    case LITERAL:
      printf("<%c>", r->as.ch);
      break;
    case ANY:
      printf("?");
      break;
    case UNION:
      printf("(");
      print_regexp(r->as.lval);
      printf(")|(");
      print_regexp(r->as.rval);
      printf(")");
      break;
    case CONCAT:
      print_regexp(r->as.lval);
      printf(".");
      print_regexp(r->as.rval);
      break;
    case KLSTAR:
      printf("(");
      print_regexp(r->as.lval);
      printf(")*");
      break;
  }
}

size_t regexp_size(regexp* r) {
  switch (r->type) {
    case UNION:
    case CONCAT:
      return 1 + regexp_size(r->as.lval) + regexp_size(r->as.rval);
    case KLSTAR:
      return 1 + regexp_size(r->as.lval);
    default:
      return 1;
  }
}

regexp* parse_top_level(struct Parser* p) {
  regexp* left = run_parser(p);
  regexp* right;
  // We reached the other side of a union
  while (p->text[p->index] == '|') {
    p->index++; // Consume the |
    if (!left) left = make_regexp_epsilon();
    if (!(right = run_parser(p))) right = make_regexp_epsilon();
    left = make_regexp(UNION, left, right);
  }
  return left;
}

char escaper(char c) {
  switch (c) {
    case 'n': c = '\n'; break;
    case 't': c = '\t'; break;
    case 'r': c = '\r'; break;
    case 'f': c = '\f'; break;
    case 'v': c = '\v'; break;
    case 'a': c = '\a'; break;
    case 'e': c = '\e'; break;
    case '0': c = '\0'; break;
  }
  return c;
}

bool look_for_char(struct Parser* p, char ch) {
  if (p->index >= p->text_len) return false;
  bool is_char = (p->text[p->index] == ch);
  if (is_char) p->index++;
  return is_char;
}

regexp* run_parser(struct Parser* p) {
  regexp* inside = NULL;
  regexp* outside = NULL;
  char* error_msg = "";
  while (p->index < p->text_len) {
    char current_char = p->text[p->index];
    switch (p->text[p->index]) {
      case '(':
        p->index++; // Consume the (
        // Parse what's inside
        if (!(inside = parse_top_level(p))) {
          if (p->err) goto cleanup;
          inside = make_regexp_epsilon();
        }
        // We reached the end of the parenthesis
        if (p->index >= p->text_len || !(p->text[p->index] == ')')) {
          error_msg = ") expected";
          goto error;
        }
        p->index++; // Consume the )
        break;
      case ')': 
      case '|':
        return NULL; // End the call stack without consuming anything
      case '?':
      case '+':
      case '*':
        p->index++; continue; // Consume unexpected modifiers
      case '.':
        inside = make_regexp_any();
        p->index++; // Consume the literal
        break;
      case '\\': // Skip the \, then parse the next character as a literal
        if (++p->index >= p->text_len) { // Check if we didn't hit the end
          error_msg = "stray trailing \\";
          goto error;
        }
        current_char = escaper(p->text[p->index]); // fallthrough
      default:
        inside = make_regexp_literal(current_char);
        p->index++; // Consume the literal
    }
    if (look_for_char(p, '?'))
      inside = make_regexp(UNION, inside, make_regexp_epsilon());
    if (look_for_char(p, '+'))
      inside = make_regexp(CONCAT, copy_regexp_deep(inside),
                  make_regexp(KLSTAR, inside, NULL));
    if (look_for_char(p, '*')) inside = make_regexp(KLSTAR, inside, NULL);
    if (!(outside = run_parser(p))) return inside;
    return make_regexp(CONCAT, inside, outside);
  }
cleanup:
  if (inside) free_regexp(inside);
  return NULL;
error:
  fprintf(stderr, "Malformed regexp, %s\n", error_msg);
  p->err = true;
  goto cleanup;
}

struct Parser* init_parser(char* text) {
  size_t text_len = strlen(text);
  bool anchored_start = (text_len > 0 && text[0] == '^');
  bool anchored_end = false;
  if (text_len > 1) {
    anchored_end = (text[text_len - 1] == '$'
                && text[text_len - 2] != '\\');
  }
  if (text_len == 1) anchored_end = (text[0] == '$');
  struct Parser* parser = malloc(sizeof(struct Parser));
  *parser = (struct Parser){
    .index = 0, .err = 0, .text = text + anchored_start,
    .text_len = text_len - anchored_start - anchored_end,
    .anchored_start = anchored_start, .anchored_end = anchored_end
  };
  return parser;
}

regexp* parse_regexp(struct Parser* parser) {
  regexp* r;
  if (parser->text_len == 0) r = make_regexp_epsilon();
  else r = parse_top_level(parser);
  if (parser->err) {
    free_regexp(r);
    return NULL;
  }
  return r;
}
