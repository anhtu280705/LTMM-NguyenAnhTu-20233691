#include "modes.h"

int pkcs7_pad(const unsigned char *in, int len, unsigned char *out){
    int i, pad;
    for(i=0;i<len;i++) out[i]=in[i];
    pad=16-(len%16);
    if(pad==16) pad=0;
    for(i=0;i<pad;i++) out[len+i]=(unsigned char)pad;
    return len+pad;
}

int pkcs7_unpad(const unsigned char *in, int len){
    int i, p;
    if(len<=0 || len%16!=0) return -1;
    p=in[len-1];
    if(p<1 || p>16) return -1;
    for(i=0;i<p;i++){
        if(in[len-1-i]!=p) return -1;
    }
    return len-p;
}
