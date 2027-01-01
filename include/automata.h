#ifndef AUTOMATA
#define AUTOMATA
#include <stdbool.h>
#include "vector.h"
#include "regexp.h"

enum LabelType {
  LABEL_EPSILON,
  LABEL_LITERAL,
  LABEL_ANY,
};

typedef struct {
  enum LabelType type;
  char ch;
} label_t;

typedef struct State {
  bool is_final;
  vector* transitions;
  size_t epoch;
} state;

typedef struct Transition {
  label_t label;
  state* target;
} transition;

typedef struct Automaton {
  size_t cur_epoch;
  bool anchored_start;
  bool anchored_end;
  state* initial;
  vector* states;
  vector* transitions;
} automaton;

#define STATE_PTR state*
#define TRANS_PTR transition*

automaton* init_automaton(size_t nb_nodes);
state* make_state(automaton* a, vector* transitions, bool is_final);
transition* make_trans(automaton* a, label_t label, state* target);
void link_states(automaton* a, char label, state* src, state* dest);
void thompson(automaton* a, regexp* re, state* initial, state* final);
void regexp_to_automaton(automaton* a, regexp* re, struct Parser* parser);
bool accepting(automaton* a, state* cur_state, char* string);
void state_free(state* s);
bool run_automaton(automaton* a, char* text);
void destroy_automaton(automaton* a);
#endif
