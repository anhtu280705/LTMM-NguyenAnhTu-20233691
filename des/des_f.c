#include "des.h"

unsigned int des_f(unsigned int r, unsigned long long k){
    unsigned long long er=des_perm(r,DES_E,32,48)^k;
    unsigned int out=0;
    int i;
    for(i=0;i<8;i++){
        int x=(int)((er>>(42-6*i))&0x3f);
        int row=((x>>4)&2)|(x&1);
        int col=(x>>1)&15;
        out=(out<<4)|(unsigned int)DES_SBOX[i][row][col];
    }
    return (unsigned int)des_perm(out,DES_P,32,32);
}
