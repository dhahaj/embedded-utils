#ifndef EMBUTIL_DEBOUNCE_H
#define EMBUTIL_DEBOUNCE_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint16_t threshold_ms; // required stable time
    uint16_t acc_ms;       // accumulated time in the "different" state
    uint8_t  state : 1;    // current stable state
    uint8_t  pending : 1;  // sample differs from stable, timer running
} emb_debouncer_t;

// Initialize with known state and threshold
static inline void emb_debounce_init(emb_debouncer_t *d, bool initial, uint16_t threshold_ms) {
    d->threshold_ms = threshold_ms;
    d->acc_ms = 0;
    d->state = initial ? 1u : 0u;
    d->pending = 0;
}

// Feed a new sample and elapsed time since last call (dt_ms).
// Returns true if the stable state changed.
bool emb_debounce_update(emb_debouncer_t *d, bool sample, uint16_t dt_ms);

// Read current stable value
static inline bool emb_debounce_read(const emb_debouncer_t *d) {
    return d->state != 0;
}

#endif
