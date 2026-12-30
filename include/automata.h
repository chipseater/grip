#ifndef AUTOMATA
#define AUTOMATA
#include <stdbool.h>
#include "vector.h"
#include "regexp.h"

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

state* make_state(vector* transitions, bool is_final, vector* state_indexer);
transition* make_trans(char label, state* target, vector* trans_indexer);
void string_automaton(state* automaton, char* string);
bool accepting(state* automaton, char* string);
state* regexp_to_automaton(regexp* re);
void trans_print(size_t indent, const transition* trans);
void state_print(size_t indent, const state* s);
void state_free(state* s);
#endif
