#include "des.h"

unsigned long long des_block(unsigned long long in, unsigned long long key, int dec, int show){
    unsigned long long sub[16], b, kq;
    unsigned int l, r, t;
    int i;
    des_keygen(key,sub);
    b=des_perm(in,DES_IP,64,64);
    l=(unsigned int)(b>>32);
    r=(unsigned int)(b&0xffffffffu);
    if(show) printf("  L0:%08x R0:%08x\n",l,r);
    for(i=0;i<16;i++){
        unsigned long long ki=dec?sub[15-i]:sub[i];
        t=r;
        r=l^des_f(r,ki);
        l=t;
        if(show) printf("  vong %d K:%012llx L:%08x R:%08x\n",i+1,ki,l,r);
    }
    kq=((unsigned long long)r<<32)|l;
    return des_perm(kq,DES_IP1,64,64);
}
