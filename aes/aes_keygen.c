#include "aes.h"

void aes_keygen(const unsigned char key[16], unsigned char rk[176]){
    int i;
    for(i=0;i<16;i++) rk[i]=key[i];
    for(i=16;i<176;i+=4){
        unsigned char t[4]={rk[i-4],rk[i-3],rk[i-2],rk[i-1]};
        if(i%16==0){
            unsigned char u=t[0]; t[0]=t[1]; t[1]=t[2]; t[2]=t[3]; t[3]=u;
            t[0]=AES_SBOX[t[0]]^AES_RCON[i/16];
            t[1]=AES_SBOX[t[1]];
            t[2]=AES_SBOX[t[2]];
            t[3]=AES_SBOX[t[3]];
        }
        rk[i]=rk[i-16]^t[0];
        rk[i+1]=rk[i-15]^t[1];
        rk[i+2]=rk[i-14]^t[2];
        rk[i+3]=rk[i-13]^t[3];
    }
}
