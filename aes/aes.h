#ifndef AES_H
#define AES_H

#include <stdio.h>
#include <math.h>

extern const unsigned char AES_SBOX[256];
extern const unsigned char AES_INV_SBOX[256];
extern const unsigned char AES_RCON[11];

unsigned char aes_xtime(unsigned char a);
unsigned char aes_mul(unsigned char a, unsigned char b);
void aes_keygen(const unsigned char key[16], unsigned char rk[176]);
void aes_subbytes(unsigned char st[16]);
void aes_inv_subbytes(unsigned char st[16]);
void aes_shiftrows(unsigned char st[16]);
void aes_inv_shiftrows(unsigned char st[16]);
void aes_mixcols(unsigned char st[16]);
void aes_inv_mixcols(unsigned char st[16]);
void aes_addkey(unsigned char st[16], const unsigned char k[16]);
void aes_enc_block(const unsigned char in[16], unsigned char out[16], const unsigned char rk[176], int show);
void aes_dec_block(const unsigned char in[16], unsigned char out[16], const unsigned char rk[176]);

#endif
