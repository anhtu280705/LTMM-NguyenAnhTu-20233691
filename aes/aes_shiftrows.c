#include "aes.h"

void aes_shiftrows(unsigned char st[16]){
    unsigned char t;
    t=st[13]; st[13]=st[9]; st[9]=st[5]; st[5]=st[1]; st[1]=t;
    t=st[2]; st[2]=st[10]; st[10]=t;
    t=st[6]; st[6]=st[14]; st[14]=t;
    t=st[3]; st[3]=st[7]; st[7]=st[11]; st[11]=st[15]; st[15]=t;
}

void aes_inv_shiftrows(unsigned char st[16]){
    unsigned char t;
    t=st[13]; st[13]=st[9]; st[9]=st[5]; st[5]=st[1]; st[1]=t;
    t=st[2]; st[2]=st[10]; st[10]=t;
    t=st[6]; st[6]=st[14]; st[14]=t;
    t=st[3]; st[3]=st[7]; st[7]=st[11]; st[11]=st[15]; st[15]=t;
}
