#include "des.h"

unsigned int des_lshift28(unsigned int v, int n){
    return ((v<<n)|(v>>(28-n)))&0x0fffffffu;
}
