#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <assert.h>
#include "regexp.h"

regexp* make_regexp_epsilon() {
  regexp* new_regexp = malloc(sizeof(regexp));
  new_regexp->type = EPSILON;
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

void free_regexp(regexp* r) {
  switch (r->type) {
    case UNION:
    case CONCAT:
      free_regexp(r->as.rval); // fallthrough
    case KLSTAR:
      free_regexp(r->as.lval); // fallthrough
    case LITERAL:
    case EPSILON:
      free(r);
  }
}

void print_regexp(regexp* r) {
  switch (r->type) {
    case EPSILON:
      printf("ε");
      break;
    case LITERAL:
      printf("<%c>", r->as.ch);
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

bool look_for_klstar(struct Parser* p) {
  if (p->index >= p->text_len) return false;
  bool is_kleene_star;
  // Perhaps there are multiple stars chained up that are redundant
  if (p->index < p->text_len && (is_kleene_star = (p->text[p->index] == '*')))
    p->index++;
  return is_kleene_star;
}

regexp* run_parser(struct Parser* p) {
  regexp* inside;
  regexp* outside;
  while (p->index < p->text_len) {
    char current_char = p->text[p->index];
    switch (current_char) {
      case '(':
        p->index++; // Consume the (
        // Parse what's inside
        if (!(inside = parse_top_level(p))) inside = make_regexp_epsilon();
        // We reached the end of the parenthesis
        if (!(p->text[p->index] == ')')) {
          fprintf(stderr, "Malformed regular expression, ) expected\n");
          p->err = true;
          return NULL;
        }
        p->index++; // Consume the )
        if (look_for_klstar(p)) inside = make_regexp(KLSTAR, inside, NULL);
        if ((outside = run_parser(p))) {
          inside = make_regexp(CONCAT, inside, outside);
        }
        return inside;
      case ')': 
      case '|':
        return NULL; // End the call stack without consuming anything
      case '*': p->index++; break; // Consume useless Kleene stars
      default:
        p->index++; // Consume the literal
        inside = make_regexp_literal(current_char);
        if (look_for_klstar(p)) inside = make_regexp(KLSTAR, inside, NULL);
        if (!(outside = run_parser(p))) return inside;
        return make_regexp(CONCAT, inside, outside);
    }
  }
  return NULL;
}
