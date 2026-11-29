#include "aes.h"

unsigned char aes_xtime(unsigned char a){
    return (a&0x80)?(unsigned char)((a<<1)^0x13):(unsigned char)(a<<1);
}

unsigned char aes_mul(unsigned char a, unsigned char b){
    unsigned char r=0;
    int i;
    for(i=0;i<8;i++){
        if(b&1) r^=a;
        a=aes_xtime(a);
        b>>=1;
    }
    return r;
}
