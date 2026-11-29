#include "des.h"

unsigned long long des_perm(unsigned long long in, const int *t, int in_len, int out_len){
    unsigned long long res=0;
    int i;
    for(i=0;i<out_len;i++){
        unsigned long long bit=(in>>(in_len-t[i]))&1ULL;
        res=(res<<1)|bit;
    }
    return res;
}
