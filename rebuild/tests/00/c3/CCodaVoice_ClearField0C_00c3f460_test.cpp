// Pass: 00c3f460_TEST PASS
// Production-linked: the member comes from the row object. `this` is raw storage at the engine/CSalBaseVoice.h layout (no vptr needed: the
// call is a qualified, non-virtual call); the test checks that 0 is returned, that m_pcBuffer (+0x0C) is cleared, and that no other byte of the
// object changes.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalBaseVoice.h"
#include <stdio.h>
#include <string.h>
static unsigned char raw[0x200], ref[0x200];
#define P(C) reinterpret_cast<C*>(raw)
#define U(b,o) (*(unsigned int*)((b)+(o)))
static int run(){
    int r = P(CSalBaseVoice)->CSalBaseVoice::SetBuffer(reinterpret_cast<const CCodaSource*>(raw+0x100));
    U(ref,0x0c) = 0;
    return r==0 && U(raw,0x0c)==0 && memcmp(ref,raw,sizeof raw)==0;
}
int main(){ unsigned i; for(i=0;i<sizeof raw;++i) raw[i]=(unsigned char)(i*7+3); memcpy(ref,raw,sizeof raw);
    if(U(raw,0x0c)==0 || !run()){ printf("00c3f460_TEST FAIL\n"); return 1;} printf("00c3f460_TEST PASS\n"); return 0; }
