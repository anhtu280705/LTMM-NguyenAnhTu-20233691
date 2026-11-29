#ifndef MODES_H
#define MODES_H

#include "../aes/aes.h"

int pkcs7_pad(const unsigned char *in, int len, unsigned char *out);
int pkcs7_unpad(const unsigned char *in, int len);
int aes_ecb_enc(const unsigned char *in, int len, unsigned char *out, const unsigned char key[16]);
int aes_ecb_dec(const unsigned char *in, int len, unsigned char *out, const unsigned char key[16]);
int aes_ctr_crypt(const unsigned char *in, int len, unsigned char *out, const unsigned char key[16], const unsigned char iv[16]);

#endif
