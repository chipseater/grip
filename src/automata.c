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

automaton* init_automaton(size_t nb_nodes) {
  automaton* a = malloc(sizeof(automaton));
  NULL_BUFFER_HANDLING(a);
  a->cur_epoch = 1;
  a->states = vect_new_with_capa(STATE_PTR, 2 * nb_nodes);
  a->transitions = vect_new_with_capa(TRANS_PTR, 4 * nb_nodes);
  a->initial = make_state(a, NULL, false);
  return a;
}

// Using a vector to keep track of where objects are to free them properly
state* make_state(automaton* a, vector* transitions, bool is_final) {
  if (transitions == NULL) transitions = vect_new(TRANS_PTR);
  state* new_state = malloc(sizeof(state)); 
  NULL_BUFFER_HANDLING(new_state);
  *new_state = 
    (state){ .transitions = transitions, .is_final = is_final, .epoch = 0 };
  vect_push(STATE_PTR, a->states, new_state);
  return new_state;
}

transition* make_trans(automaton* a, label_t label, state* target) {
  transition* new_trans = malloc(sizeof(transition));
  NULL_BUFFER_HANDLING(new_trans);
  *new_trans = (transition){ .label = label, .target = target };
  vect_push(TRANS_PTR, a->transitions, new_trans);
  return new_trans;
}

void link_states(automaton* a, char label_ch, state* src, state* dest) {
  label_t label = { .type = LABEL_LITERAL, .ch = label_ch };
  vect_push(TRANS_PTR, src->transitions, make_trans(a, label, dest));
}

void link_states_epsilon(automaton* a, state* src, state* dest) {
  label_t label = { .type = LABEL_EPSILON, .ch = '\0' };
  vect_push(TRANS_PTR, src->transitions, make_trans(a, label, dest));
}

void link_states_any(automaton* a, state* src, state* dest) {
  label_t label = { .type = LABEL_ANY, .ch = '\0' };
  vect_push(TRANS_PTR, src->transitions, make_trans(a, label, dest));
}

void thompson(automaton* a, regexp* re, state* initial, state* final) {
  switch (re->type) {
    case SET: break; // TODO
    case EPSILON:
      link_states_epsilon(a, initial, final);
      return;
    case LITERAL:
      link_states(a, re->as.ch, initial, final);
      return;
    case ANY:
      link_states_any(a, initial, final);
      return;
    case UNION:
      state* state_li = make_state(a, NULL, false);
      state* state_lf = make_state(a, NULL, false);
      state* state_ri = make_state(a, NULL, false);
      state* state_rf = make_state(a, NULL, false);
      link_states_epsilon(a, initial, state_li);
      link_states_epsilon(a, initial, state_ri);
      link_states_epsilon(a, state_lf, final);
      link_states_epsilon(a, state_rf, final);
      thompson(a, re->as.lval, state_li, state_lf);
      thompson(a, re->as.rval, state_ri, state_rf);
      return;
    case CONCAT:
      state* inter_state = make_state(a, NULL, false);
      thompson(a, re->as.lval, initial, inter_state);
      thompson(a, re->as.rval, inter_state, final);
      return;
    case KLSTAR:
      state* state_l = make_state(a, NULL, false);
      state* state_r = make_state(a, NULL, false);
      link_states_epsilon(a, initial, final);
      link_states_epsilon(a, initial, state_l);
      link_states_epsilon(a, state_r, final);
      link_states_epsilon(a, state_r, state_l);
      thompson(a, re->as.lval, state_l, state_r);
  }
}

void regexp_to_automaton(automaton* a, regexp* re, struct Parser* parser) {
  state* final = make_state(a, NULL, true);
  a->anchored_start = parser->anchored_start;
  a->anchored_end = parser->anchored_end;
  thompson(a, re, a->initial, final);
}

bool accepting(automaton* a, state* cur_state, char* string) {
  transition* cur_trans;
  cur_state->epoch = a->cur_epoch;
  bool accepted;
  if (a->anchored_end)
    accepted = cur_state->is_final && (*string == '\0');
  else
    accepted = cur_state->is_final || (*string == '\0');
  for (size_t i = 0; i < cur_state->transitions->length; i++) {
    cur_trans = vect_at(TRANS_PTR, cur_state->transitions, i);
    switch (cur_trans->label.type) {
      case LABEL_LITERAL:
        if (cur_trans->label.ch == *string) {
          a->cur_epoch++;
          accepted = accepted
                  || accepting(a, cur_trans->target, string + 1);
        }
        break;
      case LABEL_ANY:
        if (*string != '\0' && *string != '\n') {
          a->cur_epoch++;
          accepted = accepted
                  || accepting(a, cur_trans->target, string + 1);
        }
        break;
      case LABEL_EPSILON:
        if (cur_trans->target->epoch != a->cur_epoch)
          accepted = accepted
                  || accepting(a, cur_trans->target, string);
        break;
    }
  }
  return accepted;
}

void state_free(state* s) {
  if (s->transitions) vect_free(s->transitions);
  free(s);
}

bool run_automaton(automaton* a, char* text) {
  if (a->anchored_start) {
    return accepting(a, a->initial, text);
  }
  size_t text_len = strlen(text);
  bool accepted = false;
  for (size_t i = 0; i < text_len; i++) {
    accepted = accepted || accepting(a, a->initial, text + i);
  }
  return accepted;
}

void destroy_automaton(automaton* a) {
  vect_free_with_items(STATE_PTR, a->states, state_free);
  vect_free_with_items(TRANS_PTR, a->transitions, free);
  free(a);
}
