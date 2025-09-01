#include "embutil/debounce.h"

bool emb_debounce_update(emb_debouncer_t *d, bool sample, uint16_t dt_ms) {
    if ((uint8_t)sample == d->state) {
        // Sample matches stable state: clear any pending transition
        d->acc_ms = 0;
        d->pending = 0;
        return false;
    }

    // Sample differs from stable state; accumulate time
    d->pending = 1;
    uint32_t acc = (uint32_t)d->acc_ms + dt_ms;
    if (acc >= d->threshold_ms) {
        d->state = (uint8_t)sample;
        d->acc_ms = 0;
        d->pending = 0;
        return true;
    } else {
        d->acc_ms = (uint16_t)acc;
        return false;
    }
}
