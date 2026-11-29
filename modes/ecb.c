#include "modes.h"

int aes_ecb_enc(const unsigned char *in, int len, unsigned char *out, const unsigned char key[16]){
    unsigned char rk[176], blk[16];
    int plen=pkcs7_pad(in,len,out);
    int nblk=(int)ceil((double)plen/16.0);
    int b, i;
    aes_keygen(key,rk);
    for(b=0;b<nblk;b++){
        aes_enc_block(out+16*b,blk,rk,0);
        for(i=0;i<16;i++) out[16*b+i]=blk[i];
    }
    return plen;
}

int aes_ecb_dec(const unsigned char *in, int len, unsigned char *out, const unsigned char key[16]){
    unsigned char rk[176];
    int nblk, b;
    if(len<=0 || len%16!=0) return -1;
    nblk=(int)ceil((double)len/16.0);
    aes_keygen(key,rk);
    for(b=0;b<nblk;b++){
        aes_dec_block(in+16*b,out+16*b,rk);
    }
    return pkcs7_unpad(out,len);
}
