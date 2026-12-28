#ifndef AUTOMATA
#define AUTOMATA
#include <stdbool.h>
#include "vector.h"

typedef struct State {
  bool is_final;
  vector* transitions;
} state;

typedef struct Transition {
  char label;
  state* target;
} transition;

#define STATE_PTR state*
#define TRANS_PTR transition*

state* make_state(vector* transitions, bool is_final);
transition* make_trans(char label, state* target);
void string_automaton(state* automaton, char* string);
bool accepting(state* automaton, char* string);
void trans_print(size_t indent, const transition* trans);
void state_print(size_t indent, const state* s);
void state_free(state* s);
#endif
