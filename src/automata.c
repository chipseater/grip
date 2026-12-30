#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include "common.h"
#include "automata.h"
#include "regexp.h"
#include "vector.h"
#include "sv.h"

// Using a vector to keep track of where objects are to free them properly
state* make_state(vector* transitions, bool is_final, vector* state_indexer) {
  if (transitions == NULL) transitions = vect_new(TRANS_PTR);
  state* new_state = malloc(sizeof(state));
  *new_state = (state){ .transitions = transitions, .is_final = is_final };
  vect_push(STATE_PTR, state_indexer, new_state);
  return new_state;
}

transition* make_trans(char label, state* target, vector* trans_indexer) {
  transition* new_trans = malloc(sizeof(transition));
  *new_trans = (transition){ .label = label, .target = target };
  vect_push(TRANS_PTR, trans_indexer, new_trans);
  return new_trans;
}

void link_states(char label, state* src, state* dest) {
  vect_push(TRANS_PTR, src->transitions, make_trans(label, dest));
}

// Adds a string to an existing automaton
void string_automaton(state* automaton, char* string) {
  if (*string == '\0') {
    automaton->is_final = true;
    return;
  }
  vector* transitions = vect_new(TRANS_PTR);
  state* new_state = make_state(transitions, false);
  link_states(*string, automaton, new_state);
  string_automaton(new_state, string + 1);
}

void thompson(regexp* re, state* initial, state* final) {
  switch (re->type) {
    case EPSILON:
      vect_push(TRANS_PTR, initial->transitions, make_trans('\0', final));
      return;
    case LITERAL:
      vect_push(TRANS_PTR, initial->transitions, make_trans(re->as.ch, final));
      return;
    case UNION:
      state* state_li = make_state(NULL, false);
      state* state_lf = make_state(NULL, false);
      state* state_ri = make_state(NULL, false);
      state* state_rf = make_state(NULL, false);
      link_states('\0', initial, state_li);
      link_states('\0', initial, state_lf);
      link_states('\0', initial, state_ri);
      link_states('\0', initial, state_rf);
      thompson(re->as.lval, state_li, state_lf);
      thompson(re->as.rval, state_ri, state_rf);
      return;
    case CONCAT:
      state* inter_state = make_state(NULL, false);
      thompson(re->as.lval, initial, inter_state);
      thompson(re->as.rval, inter_state, final);
      return;
    case KLSTAR:
      state* state_l = make_state(NULL, false);
      state* state_r = make_state(NULL, false);
      link_states('\0', state_r, state_l);
      link_states('\0', initial, state_l);
      link_states('\0', state_r, final);
      link_states('\0', initial, final);
      thompson(re->as.lval, state_l, state_r);
  }
}

state* regexp_to_automaton(regexp* re, ) {
  state* initial = make_state(NULL, false);
  state* final = make_state(NULL, true);
  thompson(re, initial, final);
  return initial;
}

void trans_print(size_t indent, const transition* trans) {
  if (trans->label) printf("-%c->\n", trans->label);
  else printf("-ε->");
  state_print(++indent, trans->target);
}

void state_print(size_t indent, const state* s) {
  printf(s->is_final ? "FS" : "NF");
  if (s->transitions->length == 0) { printf("\n"); return; }
  for (size_t i = 0; i < indent; i++) printf(">");
  vect_print_1_arg(TRANS_PTR, s->transitions, trans_print, "\n", indent);
}

bool accepting(state* automaton, char* string) {
  bool accepted = automaton->is_final && (*string == '\0');
  transition* cur_trans;
  for (size_t i = 0; i < automaton->transitions->length; i++) {
    cur_trans = vect_at(TRANS_PTR, automaton->transitions, i);
    if (cur_trans->label == '\0' || cur_trans->label == *string) {
      return accepting(cur_trans->target, string + 1);
    }
  }
  return accepted;
}

void state_free(state* s) {
  if (s->transitions) vect_free(s->transitions);
  free(s);
}

void free_indexer(vector* ) {}
