#ifndef PQC_CORE_H
#define PQC_CORE_H

#include <stdint.h>
#include <stddef.h>

#define KYBER_N 256
#define KYBER_Q 3329

typedef struct {
    int16_t coeffs[KYBER_N];
} poly;

void asm_poly_add_mod(int16_t *r, const int16_t *a, const int16_t *b, int len);

void pqc_keygen(uint8_t *pk, uint8_t *sk);
void pqc_encaps(const uint8_t *pk, uint8_t *ct, uint8_t *ss);
int pqc_decaps(const uint8_t *ct, const uint8_t *sk, uint8_t *ss);

void random_bytes(uint8_t *out, size_t len);
int ct_verify(const uint8_t *a, const uint8_t *b, size_t len);

#endif