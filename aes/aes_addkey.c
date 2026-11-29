#include "aes.h"

void aes_addkey(unsigned char st[16], const unsigned char k[16]){
    int i;
    for(i=0;i<16;i++) st[i]^=k[i];
}
