#include <stdio.h>
#include <math.h>
#include "des/des.h"
#include "aes/aes.h"
#include "modes/modes.h"

static int eq_b(const unsigned char *a, const unsigned char *b, int n){
    int i;
    for(i=0;i<n;i++) if(a[i]!=b[i]) return 0;
    return 1;
}

static int s_len(const char *s){
    int n=0;
    while(s[n]!='\0') n++;
    return n;
}

static void pr_hex(const unsigned char *a, int n){
    int i;
    for(i=0;i<n;i++) printf("%02x",a[i]);
}

static int test_aes_vec(const char *ten, const unsigned char pt[16], const unsigned char k[16], const unsigned char exp_ct[16]){
    unsigned char rk[176], ct[16], dec[16];
    int ok;
    printf("--- %s ---\n",ten);
    aes_keygen(k,rk);
    aes_enc_block(pt,ct,rk,1);
    aes_dec_block(ct,dec,rk);
    ok=eq_b(ct,exp_ct,16) && eq_b(dec,pt,16);
    printf("enc:"); pr_hex(ct,16); printf(" exp:"); pr_hex(exp_ct,16);
    printf(" dec:"); pr_hex(dec,16); printf(" [%s]\n\n",ok?"PASS":"FAIL");
    return ok;
}

int main(void){
    int pass=0;
    unsigned long long c1, d1, c2, d2;
    unsigned char k_lop[16]={0}, pt_lop[16]={0};
    unsigned char exp_lop[16]={0x04,0x10,0xbe,0xfc,0xcd,0xe6,0x94,0x4b,0x69,0xdd,0x00,0x7d,0xeb,0xe3,0x9a,0x9d};
    unsigned char k_s42[16]={0x0f,0x15,0x71,0xc9,0x47,0xd9,0xe8,0x59,0x0c,0xb7,0xad,0xd6,0xaf,0x7f,0x67,0x98};
    unsigned char pt_s42[16]={0x01,0x23,0x45,0x67,0x89,0xab,0xcd,0xef,0xfe,0xdc,0xba,0x98,0x76,0x54,0x32,0x10};
    unsigned char exp_s42[16]={0xff,0x0b,0x84,0x4a,0x08,0x53,0xbf,0x7c,0x69,0x34,0xab,0x43,0x64,0x14,0x8f,0xb9};
    unsigned char k_fips[16]={0x2b,0x7e,0x15,0x16,0x28,0xae,0xd2,0xa6,0xab,0xf7,0x15,0x88,0x09,0xcf,0x4f,0x3c};
    unsigned char pt_fips[16]={0x32,0x43,0xf6,0xa8,0x88,0x5a,0x30,0x8d,0x31,0x31,0x98,0xa2,0xe0,0x37,0x07,0x34};
    unsigned char exp_fips[16]={0x39,0x25,0x84,0x1d,0x02,0xdc,0x09,0xfb,0xdc,0x11,0x85,0x97,0x19,0x6a,0x0b,0x32};
    const char *txt1="Nguyen Anh Tu 20233691 - Ly thuyet mat ma C!";
    const char *txt2="LTMM-HUST-202336LTMM-HUST-202336";
    unsigned char iv[16]={0xf0,0xf1,0xf2,0xf3,0xf4,0xf5,0xf6,0xf7,0xf8,0xf9,0xfa,0xfb,0xfc,0xfd,0xfe,0xff};
    unsigned char ct[256], pt_out[256];
    int l1=s_len(txt1), l2=s_len(txt2), cl1, dl1, cl2, dl2, ok_ecb, ok_ctr;

    printf("=== DES ===\n--- DES 1 ---\n");
    c1=des_block(0x02468aceeca86420ULL,0x0f1571c947d9e859ULL,0,1);
    d1=des_block(c1,0x0f1571c947d9e859ULL,1,0);
    if(c1==0xda02ce3a89ecac3bULL && d1==0x02468aceeca86420ULL){ pass++; printf("enc:%016llx dec:%016llx [PASS]\n\n",c1,d1); }
    else printf("enc:%016llx exp:da02ce3a89ecac3b dec:%016llx [FAIL]\n\n",c1,d1);

    printf("--- DES 2 ---\n");
    c2=des_block(0x0123456789abcdefULL,0x133457799bbcdff1ULL,0,1);
    d2=des_block(c2,0x133457799bbcdff1ULL,1,0);
    if(c2==0x85e813540f0ab405ULL && d2==0x0123456789abcdefULL){ pass++; printf("enc:%016llx dec:%016llx [PASS]\n\n",c2,d2); }
    else printf("enc:%016llx exp:85e813540f0ab405 dec:%016llx [FAIL]\n\n",c2,d2);

    printf("=== AES-128 ===\n");
    pt_lop[15]=0x11;
    pass+=test_aes_vec("AES tren lop",pt_lop,k_lop,exp_lop);
    pass+=test_aes_vec("AES slide 42",pt_s42,k_s42,exp_s42);
    pass+=test_aes_vec("AES slide 38-40",pt_fips,k_fips,exp_fips);

    printf("=== CHE DO ECB (PKCS#7) ===\n");
    cl1=aes_ecb_enc((const unsigned char*)txt1,l1,ct,k_fips);
    dl1=aes_ecb_dec(ct,cl1,pt_out,k_fips);
    printf("Text1 (%dB -> %dB) CT: ",l1,cl1); pr_hex(ct,cl1); printf("\n");
    ok_ecb=(dl1==l1 && eq_b(pt_out,(const unsigned char*)txt1,l1));
    cl2=aes_ecb_enc((const unsigned char*)txt2,l2,ct,k_fips);
    dl2=aes_ecb_dec(ct,cl2,pt_out,k_fips);
    printf("Text2 (%dB -> %dB) CT: ",l2,cl2); pr_hex(ct,cl2); printf("\n");
    ok_ecb=ok_ecb && (dl2==l2 && eq_b(pt_out,(const unsigned char*)txt2,l2));
    if(ok_ecb){ pass++; printf("ECB [PASS]\n\n"); } else printf("ECB [FAIL]\n\n");

    printf("=== CHE DO CTR (KHONG PADDING) ===\n");
    cl1=aes_ctr_crypt((const unsigned char*)txt1,l1,ct,k_fips,iv);
    dl1=aes_ctr_crypt(ct,cl1,pt_out,k_fips,iv);
    printf("Text1 (%dB -> %dB) CT: ",l1,cl1); pr_hex(ct,cl1); printf("\n");
    ok_ctr=(dl1==l1 && eq_b(pt_out,(const unsigned char*)txt1,l1));
    cl2=aes_ctr_crypt((const unsigned char*)txt2,l2,ct,k_fips,iv);
    dl2=aes_ctr_crypt(ct,cl2,pt_out,k_fips,iv);
    printf("Text2 (%dB -> %dB) CT: ",l2,cl2); pr_hex(ct,cl2); printf("\n");
    ok_ctr=ok_ctr && (dl2==l2 && eq_b(pt_out,(const unsigned char*)txt2,l2) && !eq_b(ct,ct+16,16));
    if(ok_ctr){ pass++; printf("CTR [PASS]\n\n"); } else printf("CTR [FAIL]\n\n");

    printf("TONG KET: %d/7 PASS\n",pass);
    return 0;
}
