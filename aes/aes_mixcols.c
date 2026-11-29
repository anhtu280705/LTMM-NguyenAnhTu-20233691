#include "aes.h"

void aes_mixcols(unsigned char st[16]){
    int c;
    for(c=0;c<4;c++){
        int i=4*c;
        unsigned char a0=st[i],a1=st[i+1],a2=st[i+2],a3=st[i+3];
        st[i]=aes_mul(2,a0)^aes_mul(3,a1)^a2^a3;
        st[i+1]=a0^aes_mul(2,a1)^aes_mul(3,a2)^a3;
        st[i+2]=a0^a1^aes_mul(2,a2)^aes_mul(3,a3);
        st[i+3]=aes_mul(3,a0)^a1^a2^aes_mul(2,a3);
    }
}

void aes_inv_mixcols(unsigned char st[16]){
    int c;
    for(c=0;c<4;c++){
        int i=4*c;
        unsigned char a0=st[i],a1=st[i+1],a2=st[i+2],a3=st[i+3];
        st[i]=aes_mul(0x0e,a0)^aes_mul(0x0b,a1)^aes_mul(0x0d,a2)^aes_mul(0x09,a3);
        st[i+1]=aes_mul(0x09,a0)^aes_mul(0x0e,a1)^aes_mul(0x0b,a2)^aes_mul(0x0d,a3);
        st[i+2]=aes_mul(0x0d,a0)^aes_mul(0x09,a1)^aes_mul(0x0e,a2)^aes_mul(0x0b,a3);
        st[i+3]=aes_mul(0x0b,a0)^aes_mul(0x0d,a1)^aes_mul(0x09,a2)^aes_mul(0x0e,a3);
    }
}
