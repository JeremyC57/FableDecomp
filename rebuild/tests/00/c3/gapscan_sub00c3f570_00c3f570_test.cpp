// Pass: PASS_00c3f570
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
// The member is protected: a test-only derived type reaches it with a qualified (non-virtual) call; it is never constructed.
struct XAccess : CSalSwBaseVoice {
    static unsigned int Obj(){ return P(XAccess)->CSalSwBaseVoice::GetPlatformObjectSize(); }
    static unsigned int Loop(){ return P(XAccess)->CSalSwBaseVoice::GetPlatformBufferLoopStart(); }
    static unsigned int End(){ return P(XAccess)->CSalSwBaseVoice::GetPlatformBufferEnd(); }
    static void Rev(){ P(XAccess)->CSalSwBaseVoice::MixReverbInput((CSalReverb*)0,*(CSalSwBuffer*)(raw+0x100),7); }
    static void Chan(){ P(XAccess)->CSalSwBaseVoice::MixChannel(*(CSalSwBuffer*)(raw+0x100),3,4); }
};
#define U(o) (*(unsigned int*)(raw+(o)))
static void snap(){ memcpy(ref,raw,sizeof raw); }
static int same(){ return memcmp(ref,raw,sizeof raw)==0; }
static int run(){
    U(0x64)=0x12345678; snap(); return XAccess::End()==0x12345678 && same();
}
int main(){ unsigned i; for(i=0;i<sizeof raw;++i) raw[i]=(unsigned char)(i*7+3); snap();
    if(!run()){ printf("00c3f570_TEST FAIL\n"); return 1;} printf("PASS_00c3f570\n"); return 0; }
