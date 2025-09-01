#include <assert.h>
#include <stdio.h>
#include "embutil/debounce.h"

int main(void) {
    emb_debouncer_t d;
    emb_debounce_init(&d, false, 5); // 5 ms stable needed

    // Pulse shorter than threshold: no change
    assert(!emb_debounce_update(&d, true, 2));
    assert(!emb_debounce_update(&d, false, 2));
    assert(emb_debounce_read(&d) == false);

    // Sustained change past threshold: flips
    assert(!emb_debounce_update(&d, true, 3));
    assert( emb_debounce_update(&d, true, 3));
    assert(emb_debounce_read(&d) == true);

    printf("debounce tests passed\n");
    return 0;
}
