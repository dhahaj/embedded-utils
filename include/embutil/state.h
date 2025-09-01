#ifndef EMBUTIL_STATE_H
#define EMBUTIL_STATE_H

#include <stdint.h>

// Minimal state-machine skeleton: no I/O inside transitions.
// You provide the switch() with your states; we give structure.

typedef int32_t emb_state_t;

typedef struct {
    emb_state_t cur;
    void (*on_enter)(emb_state_t s);
    void (*on_exit)(emb_state_t s);
} emb_sm_t;

static inline void emb_sm_init(emb_sm_t *sm, emb_state_t initial,
                               void (*on_enter)(emb_state_t),
                               void (*on_exit)(emb_state_t)) {
    sm->cur = initial;
    sm->on_enter = on_enter;
    sm->on_exit = on_exit;
    if (sm->on_enter) sm->on_enter(sm->cur);
}

static inline void emb_sm_transition(emb_sm_t *sm, emb_state_t next) {
    if (next == sm->cur) return;
    if (sm->on_exit) sm->on_exit(sm->cur);
    sm->cur = next;
    if (sm->on_enter) sm->on_enter(sm->cur);
}

#endif
