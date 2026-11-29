#ifndef DES_H
#define DES_H

#include <stdio.h>
#include <math.h>

extern const int DES_IP[64];
extern const int DES_IP1[64];
extern const int DES_E[48];
extern const int DES_P[32];
extern const int DES_PC1[56];
extern const int DES_PC2[48];
extern const int DES_SH[16];
extern const int DES_SBOX[8][4][16];

unsigned long long des_perm(unsigned long long in, const int *t, int in_len, int out_len);
unsigned int des_lshift28(unsigned int v, int n);
void des_keygen(unsigned long long key, unsigned long long sub[16]);
unsigned int des_f(unsigned int r, unsigned long long k);
unsigned long long des_block(unsigned long long in, unsigned long long key, int dec, int show);

#endif
