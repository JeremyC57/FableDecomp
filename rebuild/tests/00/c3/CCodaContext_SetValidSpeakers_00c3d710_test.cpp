#include <stddef.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#define FABLE_RETAIL_CODA_OUTPUT_CONFIG
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#ifndef _MSC_VER
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#include "engine/CSalPlatform.h"
#include "engine/CodaCaps.h"
#include "engine/CodaPositionApi.h"

CCodaObjectBase::~CCodaObjectBase() {}
extern "C" void FABLE_CDECL CodaFree(void* p) { std::free(p); }
CCodaContext CODA;
int CODA_Error;
_CCAPS g_SalCaps;
bool CCodaContext::SetOutputConfig(COUTPUTCONFIG config,int) { SetValidSpeakers(config);return true; }
static void check(COUTPUTCONFIG config) {
    unsigned char before[sizeof(g_SalCaps)];
    std::memset(&g_SalCaps,0x5a,sizeof(g_SalCaps));
    std::memcpy(before,&g_SalCaps,sizeof(g_SalCaps));
    int count=2;unsigned mask=3;
    if (config==C_OUTPUT_NONE) {count=0;mask=0;}
    if (config==C_OUTPUT_QUAD) {count=4;mask=0x33;}
    if (config==C_OUTPUT_5POINT1 || config==C_OUTPUT_DOLBY_DIGITAL || config==C_OUTPUT_DTS) {count=6;mask=0x3f;}
    if (config==C_OUTPUT_7POINT1) {count=8;mask=0xff;}
    assert(CODA.SetOutputConfig(config,0));
    assert(g_SalCaps.nSpeakers==count && g_SalCaps.ffSpeakers==mask);
    std::memcpy(before+offsetof(_CCAPS,nSpeakers),&count,sizeof(count));
    std::memcpy(before+offsetof(_CCAPS,ffSpeakers),&mask,sizeof(mask));
    assert(!std::memcmp(before,&g_SalCaps,sizeof(g_SalCaps)));
}
int main() {
    for(unsigned c=0;c<512;++c) check(static_cast<COUTPUTCONFIG>(c));
    check(C_OUTPUT_DOLBY_DIGITAL);check(C_OUTPUT_DTS);check(C_OUTPUT_UNKNOWN);
    std::puts("00c3d710_TEST PASS 515");return 0;
}
