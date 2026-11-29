#include "aes.h"

static void pr16(const unsigned char *a){
    int i;
    for(i=0;i<16;i++) printf("%02x",a[i]);
}

void aes_enc_block(const unsigned char in[16], unsigned char out[16], const unsigned char rk[176], int show){
    int i,r;
    for(i=0;i<16;i++) out[i]=in[i];
    aes_addkey(out,rk);
    for(r=1;r<=10;r++){
        aes_subbytes(out);
        aes_shiftrows(out);
        if(r<10) aes_mixcols(out);
        aes_addkey(out,rk+16*r);
        if(show){
            printf("  vong %d K:",r); pr16(rk+16*r);
            printf(" st:"); pr16(out); printf("\n");
        }
    }
}

void aes_dec_block(const unsigned char in[16], unsigned char out[16], const unsigned char rk[176]){
    int i,r;
    for(i=0;i<16;i++) out[i]=in[i];
    aes_addkey(out,rk+160);
    for(r=1;r<=9;r++){
        aes_inv_shiftrows(out);
        aes_inv_subbytes(out);
        aes_addkey(out,rk+16*r);
        aes_inv_mixcols(out);
    }
    aes_inv_shiftrows(out);
    aes_inv_subbytes(out);
    aes_addkey(out,rk);
}
