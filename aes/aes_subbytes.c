#include "aes.h"

void aes_subbytes(unsigned char st[16]){
    int i;
    for(i=0;i<16;i++) st[i]=AES_SBOX[st[i]];
}

void aes_inv_subbytes(unsigned char st[16]){
    int i;
    for(i=0;i<16;i++) st[i]=AES_INV_SBOX[st[i]];
}
