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
static unsigned calls;
static COUTPUTCONFIG expectedConfig;
static int expectedSeparation;
static bool result;
bool CCodaContext::SetOutputConfig(COUTPUTCONFIG c,int sep) {
    assert(this == &CODA && c == expectedConfig && sep == expectedSeparation);
    ++calls;
    return result;
}
int main() {
    const COUTPUTCONFIG configs[]={C_OUTPUT_NONE,C_OUTPUT_HEADPHONES,C_OUTPUT_STEREO,C_OUTPUT_QUAD,C_OUTPUT_DOLBY_DIGITAL,C_OUTPUT_UNKNOWN};
    const int separations[]={-1,0,1,60,180,181,2147483647};
    for (unsigned c=0;c<6;++c) for (unsigned j=0;j<7;++j) for(unsigned flag=0;flag<2;++flag) {
        result=flag!=0;expectedConfig=configs[c];expectedSeparation=separations[j];
        assert(CODA_SetOutputConfig(expectedConfig,expectedSeparation)==int(result));
    }
    assert(calls==84);
    std::puts("00c335c0_TEST PASS 84"); return 0;
}
