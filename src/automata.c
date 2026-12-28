#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include "common.h"
#include "regexp.h"
#include "vector.h"
#include "sv.h"

state* make_state(vector* transitions, bool is_final) {
  if (transitions == NULL) transitions = vect_new(TRANS_PTR);
  state* new_state = malloc(sizeof(state));
  *new_state = (state){ .transitions = transitions, .is_final = is_final };
  return new_state;
}

transition* make_trans(char label, state* target) {
  transition* new_trans = malloc(sizeof(transition));
  *new_trans = (transition){ .label = label, .target = target };
  return new_trans;
}

// Adds a string to an existing automaton
void string_automaton(state* automaton, char* string) {
  if (*string == '\0') {
    printf("Made final\n");
    automaton->is_final = true;
    return;
  }
  vector* transitions = vect_new(TRANS_PTR);
  state* new_state = make_state(transitions, false);
  transition* new_trans = make_trans(*string, new_state);
  vect_push(TRANS_PTR, automaton->transitions, new_trans);
  string_automaton(new_state, string + 1);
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
    if (cur_trans->label == *string) {
      return accepting(cur_trans->target, string + 1);
    }
  }
  return accepted;
}

// Deep-frees a state
void state_free(state* s) {
  if (s->transitions) {
    for (size_t i = 0; i < s->transitions->length; i++) {
      transition* cur_trans = vect_at(TRANS_PTR, s->transitions, i);
      state_free(cur_trans->target);
      free(cur_trans);
    }
    vect_free(s->transitions);
  }
  free(s);
}
