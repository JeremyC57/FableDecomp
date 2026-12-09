// Pass: 00c59880_TEST PASS
// Production-linked: the member comes from the row object. `this` is raw storage at the engine/CSalBaseVoice.h layout (no vptr needed: the
// call is a qualified, non-virtual call through a test-only derived accessor, since the member is protected); the test checks that
// m_pcBuffer (+0x0C) takes the buffer's address for either bResume and that no other byte of the object changes.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalBaseVoice.h"
#include <stdio.h>
#include <string.h>
struct TestVoice : CSalBaseVoice {
    void Call(const CSalBuffer& b, bool r) { CSalBaseVoice::SetPlayBuffer(b, r); }
};
static unsigned char raw[0x200], ref[0x200], buf[0x40];
#define U(b,o) (*(unsigned int*)((b)+(o)))
static int run(bool resume, unsigned char* p){
    reinterpret_cast<TestVoice*>(raw)->Call(*reinterpret_cast<const CSalBuffer*>(p), resume);
    U(ref,0x0c) = (unsigned int)p;
    return U(raw,0x0c)==(unsigned int)p && memcmp(ref,raw,sizeof raw)==0;
}
int main(){ unsigned i; for(i=0;i<sizeof raw;++i) raw[i]=(unsigned char)(i*7+3); memcpy(ref,raw,sizeof raw);
    if(!run(false, buf) || !run(true, buf+0x20)){ printf("00c59880_TEST FAIL\n"); return 1;} printf("00c59880_TEST PASS\n"); return 0; }
