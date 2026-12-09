// Pass: PASS_00c551c0
// Production-linked: the member comes from the row object. `this` is raw storage at the engine/CSalSw3DVoice.h layout (no vptr needed: the call is a
// qualified, non-virtual call); the test checks the result and that no other byte of the object changes.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#include "engine/CSalSw3DVoice.h"
#include <stdio.h>
#include <string.h>
static unsigned char raw[0x200], ref[0x200];
#define P(C) reinterpret_cast<C*>(raw)
#define U(o) (*(unsigned int*)(raw+(o)))
static void snap(){ memcpy(ref,raw,sizeof raw); }
static int same(){ return memcmp(ref,raw,sizeof raw)==0; }
static int run(){
    P(CSalSw3DVoice)->CSalSw3DVoice::MixReverbInput((CSalReverb*)0,*(CSalSwBuffer*)(raw+0x100),7); return same();
}
int main(){ unsigned i; for(i=0;i<sizeof raw;++i) raw[i]=(unsigned char)(i*7+3); snap();
    if(!run()){ printf("00c551c0_TEST FAIL\n"); return 1;} printf("PASS_00c551c0\n"); return 0; }
