// Pass: PASS_00c3f450
// Production-linked: the member comes from the row object. `this` is raw storage at the engine/CSalBaseVoice.h layout (no vptr needed: the
// call is a qualified, non-virtual call); the test checks the result and that no byte of the object changes.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalBaseVoice.h"
#include <stdio.h>
#include <string.h>
static unsigned char raw[0x200], ref[0x200];
#define P(C) reinterpret_cast<C*>(raw)
static void snap(){ memcpy(ref,raw,sizeof raw); }
static int same(){ return memcmp(ref,raw,sizeof raw)==0; }
static int run(){
    return P(CSalBaseVoice)->CSalBaseVoice::IsCreated()==false && same();
}
int main(){ unsigned i; for(i=0;i<sizeof raw;++i) raw[i]=(unsigned char)(i*7+3); snap();
    if(!run()){ printf("FAIL_00c3f450\n"); return 1;} printf("PASS_00c3f450\n"); return 0; }
