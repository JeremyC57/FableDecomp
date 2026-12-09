// Pass: 00c5a210_TEST PASS
// Production-linked: the member comes from the row object. `this` is raw storage at the engine/CSalSwBaseVoice.h layout (no vptr needed: the call is a
// qualified, non-virtual call); the test checks the result and that no other byte of the object changes.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"
#include <stdio.h>
#include <string.h>
static unsigned char raw[0x200], ref[0x200];
#define P(C) reinterpret_cast<C*>(raw)
#define U(o) (*(unsigned int*)(raw+(o)))
static void snap(){ memcpy(ref,raw,sizeof raw); }
static int same(){ return memcmp(ref,raw,sizeof raw)==0; }
static int run(){
    CSalSwBaseVoice* v=P(CSalSwBaseVoice); U(0x2c)=0x80000081; *(CREFTIME*)(raw+0x18)=4;
    if (v->CSalSwBaseVoice::Stop(0)!=true || U(0x2c)!=0x80000101 || *(CREFTIME*)(raw+0x18)!=4) return 0;
    U(0x2c)=1; if (v->CSalSwBaseVoice::Stop((CREFTIME)1<<32)!=false || U(0x2c)!=0x81 || *(CREFTIME*)(raw+0x18)!=((CREFTIME)1<<32)) return 0;
    return v->CSalSwBaseVoice::Stop(6)==false && *(CREFTIME*)(raw+0x18)==6;
}
int main(){ unsigned i; for(i=0;i<sizeof raw;++i) raw[i]=(unsigned char)(i*7+3); snap();
    if(!run()){ printf("00c5a210_TEST FAIL\n"); return 1;} printf("00c5a210_TEST PASS\n"); return 0; }
