#include "modes.h"

int aes_ctr_crypt(const unsigned char *in, int len, unsigned char *out, const unsigned char key[16], const unsigned char iv[16]){
    unsigned char rk[176], ctr[16], ks[16];
    int nblk=(int)ceil((double)len/16.0);
    int b, i, take;
    aes_keygen(key,rk);
    for(i=0;i<16;i++) ctr[i]=iv[i];
    for(b=0;b<nblk;b++){
        aes_enc_block(ctr,ks,rk,0);
        take=len-16*b;
        if(take>16) take=16;
        for(i=0;i<take;i++) out[16*b+i]=in[16*b+i]^ks[i];
        for(i=15;i>=0;i--){ ctr[i]++; if(ctr[i]!=0) break; }
    }
    return len;
}
