#include "pqc_core.h"
#include <stdlib.h>

static uint32_t rng_state = 123456789;

void random_bytes(uint8_t *out, size_t len) {
    for(size_t i=0; i<len; i++) {
        rng_state ^= rng_state << 13;
        rng_state ^= rng_state >> 17;
        rng_state ^= rng_state << 5;
        out[i] = (uint8_t)(rng_state & 0xFF);
    }
}

int ct_verify(const uint8_t *a, const uint8_t *b, size_t len) {
    uint8_t r = 0;
    for(size_t i=0; i<len; i++) {
        r |= a[i] ^ b[i];
    }
    return (-(int)(r > 0)); 
}