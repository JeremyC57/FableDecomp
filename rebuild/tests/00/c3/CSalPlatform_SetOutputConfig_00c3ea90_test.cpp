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
int main() {
    CSalPlatform platform;
    unsigned char before[sizeof(platform)];
    std::memcpy(before,&platform,sizeof(platform));
    const int separations[]={-1,0,60,180,2147483647};
    unsigned cases=0;
    for (unsigned config=0;config<256;++config) for (int j=0;j<5;++j) {
        assert(platform.SetOutputConfig(static_cast<COUTPUTCONFIG>(config),separations[j])==C_ERR_PLATFORM);
        assert(!std::memcmp(before,&platform,sizeof(platform)));
        ++cases;
    }
    assert(cases==1280); std::puts("00c3ea90_TEST PASS 1280");return 0;
}
