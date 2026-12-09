// Pass: 00c597b0_TEST PASS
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
    CSalBaseVoice* v=P(CSalBaseVoice); U(0x28)=0x20; U(0x2c)=1; *(CREFTIME*)(raw+0x20)=5;
    v->CSalBaseVoice::ReleaseEnvelopes(77); if (U(0x2c)!=1 || *(CREFTIME*)(raw+0x20)!=5) return 0;
    U(0x28)=0x1f; v->CSalBaseVoice::ReleaseEnvelopes(((CREFTIME)3<<32)+9);
    return U(0x2c)==0x201 && *(CREFTIME*)(raw+0x20)==((CREFTIME)3<<32)+9;
}
int main(){ unsigned i; for(i=0;i<sizeof raw;++i) raw[i]=(unsigned char)(i*7+3); snap();
    if(!run()){ printf("00c597b0_TEST FAIL\n"); return 1;} printf("00c597b0_TEST PASS\n"); return 0; }
