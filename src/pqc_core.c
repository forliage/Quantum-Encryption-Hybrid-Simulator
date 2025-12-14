#include "pqc_core.h"
#include <string.h>
#include <stdio.h>

void poly_getnoise(poly *r) {
    uint8_t buf[KYBER_N * 2];
    random_bytes(buf, KYBER_N * 2);
    for(int i=0; i<KYBER_N; i++) {
        int16_t a = (buf[2*i] & 0x3);
        int16_t b = (buf[2*i+1] & 0x3);
        r->coeffs[i] = (a - b);
    }
}

void poly_mul(poly *r, const poly *a, const poly *b) {
    int32_t res[KYBER_N * 2] = {0};
    
    for(int i=0; i<KYBER_N; i++) {
        for(int j=0; j<KYBER_N; j++) {
            res[i+j] += (int32_t)a->coeffs[i] * b->coeffs[j];
            res[i+j] %= KYBER_Q;
        }
    }
    for(int i = KYBER_N; i < 2*KYBER_N - 1; i++) {
        res[i - KYBER_N] = (res[i - KYBER_N] - res[i]);
        while(res[i - KYBER_N] < 0) res[i - KYBER_N] += KYBER_Q;
        res[i - KYBER_N] %= KYBER_Q;
    }
    for(int i=0; i<KYBER_N; i++) r->coeffs[i] = (int16_t)res[i];
}

void pqc_keygen(uint8_t *pk, uint8_t *sk) {
    poly s, e, a, t;

    random_bytes((uint8_t*)a.coeffs, sizeof(a.coeffs)); 

    poly_getnoise(&s);
    poly_getnoise(&e);

    poly_mul(&t, &a, &s);

    asm_poly_add_mod(t.coeffs, t.coeffs, e.coeffs, KYBER_N);

    memcpy(pk, &t, sizeof(poly));
    memcpy(sk, &s, sizeof(poly));
}

void pqc_encaps(const uint8_t *pk_bytes, uint8_t *ct, uint8_t *ss) {
    poly a, t, r, e1, e2, u, v;
    random_bytes((uint8_t*)a.coeffs, sizeof(a.coeffs));
    
    memcpy(&t, pk_bytes, sizeof(poly));
    
    poly_getnoise(&r);
    poly_getnoise(&e1);
    poly_getnoise(&e2);

    poly_mul(&u, &a, &r);
    asm_poly_add_mod(u.coeffs, u.coeffs, e1.coeffs, KYBER_N);

    random_bytes(ss, 32); 

    poly_mul(&v, &t, &r);
    asm_poly_add_mod(v.coeffs, v.coeffs, e2.coeffs, KYBER_N);

    for(int i=0; i<32; i++) {
        for(int j=0; j<8; j++) {
            if((ss[i] >> j) & 1) {
                v.coeffs[8*i+j] += (KYBER_Q / 2);
            }
        }
    }

    memcpy(ct, &u, sizeof(poly));
    memcpy(ct + sizeof(poly), &v, sizeof(poly));
}

int pqc_decaps(const uint8_t *ct, const uint8_t *sk_bytes, uint8_t *ss) {
    poly u, v, s, res;
    memcpy(&u, ct, sizeof(poly));
    memcpy(&v, ct + sizeof(poly), sizeof(poly));
    memcpy(&s, sk_bytes, sizeof(poly));

    poly tmp;
    poly_mul(&tmp, &u, &s);

    for(int i=0; i<KYBER_N; i++) {
        res.coeffs[i] = v.coeffs[i] - tmp.coeffs[i];
        while(res.coeffs[i] < 0) res.coeffs[i] += KYBER_Q;
    }

    for(int i=0; i<32; i++) {
        ss[i] = 0;
        for(int j=0; j<8; j++) {
            int16_t val = res.coeffs[8*i+j];
            if (val > (KYBER_Q/4) && val < (3*KYBER_Q/4)) {
                ss[i] |= (1 << j);
            }
        }
    }
  
    return 0;
}