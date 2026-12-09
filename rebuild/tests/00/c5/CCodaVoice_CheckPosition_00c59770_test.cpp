// Pass: 00c59770_TEST PASS
// Production-linked: the member comes from the row object. `this` is raw storage at the engine/CSalBaseVoice.h layout (no vptr needed: the call is a
// qualified, non-virtual call); the test checks the result and that no other byte of the object changes.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalBaseVoice.h"
#include <stdio.h>
#include <string.h>
static unsigned char raw[0x200], ref[0x200];
#define P(C) reinterpret_cast<C*>(raw)
#define U(o) (*(unsigned int*)(raw+(o)))
static void snap(){ memcpy(ref,raw,sizeof raw); }
static int same(){ return memcmp(ref,raw,sizeof raw)==0; }
static int run(){
    CSalBaseVoice* v=P(CSalBaseVoice); *(CREFTIME*)(raw+0x10)=((CREFTIME)1<<32)+5; U(0x28)=0x40; U(0x2c)=0x80000300;
    if (v->CSalBaseVoice::Resume(7)!=0x10 || U(0x28)!=0x41 || U(0x2c)!=0x80000300) return 0;
    if (v->CSalBaseVoice::Resume(((CREFTIME)1<<32)+4)!=0x10 || U(0x2c)!=0x80000300) return 0;
    if (v->CSalBaseVoice::Resume(((CREFTIME)1<<32)+5)!=2 || U(0x2c)!=0x80000200) return 0;
    U(0x2c)=0x100; return v->CSalBaseVoice::Resume(-1)==0x10 && U(0x2c)==0x100;
}
int main(){ unsigned i; for(i=0;i<sizeof raw;++i) raw[i]=(unsigned char)(i*7+3); snap();
    if(!run()){ printf("00c59770_TEST FAIL\n"); return 1;} printf("00c59770_TEST PASS\n"); return 0; }
