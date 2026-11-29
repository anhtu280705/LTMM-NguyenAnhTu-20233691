#include "des.h"

void des_keygen(unsigned long long key, unsigned long long sub[16]){
    unsigned long long k56=des_perm(key,DES_PC1,64,56);
    unsigned int c=(unsigned int)((k56>>28)&0x0fffffffu);
    unsigned int d=(unsigned int)(k56&0x0fffffffu);
    int i;
    for(i=0;i<16;i++){
        c=des_lshift28(c,DES_SH[i]);
        d=des_lshift28(d,DES_SH[i]);
        sub[i]=des_perm(((unsigned long long)c<<28)|d,DES_PC2,56,48);
    }
}
