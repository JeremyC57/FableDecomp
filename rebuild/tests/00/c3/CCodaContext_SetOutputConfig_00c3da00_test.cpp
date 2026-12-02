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
static int expectedSep, platformError, callbacks, updates, platformCalls;
static CSalPlatform* expectedPlatform;
static CCodaContext* expectedContext;
static COUTPUTCONFIG expectedConfig;
static void FABLE_STDCALL callback(int error) {assert(error==platformError && CODA_Error==error);++callbacks;}
int CSalPlatform::SetOutputConfig(COUTPUTCONFIG config,int separation) {
    assert(this==expectedPlatform && config==expectedConfig && separation==expectedSep);
    ++platformCalls;return platformError;
}
void CCodaContext::SetValidSpeakers(COUTPUTCONFIG config) { assert(this==expectedContext && expectedConfig==config);++updates; }
int main() {
    CCodaContext second;
    CSalPlatform platform;
    expectedPlatform=&platform;
    const int errors[]={0,-8,-1,17};
    const int angles[]={-1,0,60,180,360};
    unsigned cases=0;
    for (int which=0;which<2;++which) for (int prior=0;prior<2;++prior)
    for (int cb=0;cb<2;++cb) for (int err=0;err<4;++err) for(int i=0;i<5;++i)
    for (int c=0;c<9;++c) {
        unsigned flags=0x120400u*unsigned(c);
        expectedContext=which?&second:&CODA;
        unsigned char* obj=reinterpret_cast<unsigned char*>(expectedContext);
        void (FABLE_STDCALL *hook)(int)=cb?callback:0;
        std::memcpy(obj+4,&expectedPlatform,sizeof(expectedPlatform));
        std::memcpy(obj+0xa4,&flags,sizeof(flags));
        std::memcpy(reinterpret_cast<unsigned char*>(&CODA)+0x7c,&hook,sizeof(hook));
        unsigned char before[sizeof(second)];std::memcpy(before,obj,sizeof(before));
        CODA_Error=prior?123:0;
        platformError=errors[err]; expectedConfig=static_cast<COUTPUTCONFIG>(1u<<c);expectedSep=angles[i];
        callbacks=updates=platformCalls=0;
        bool result=expectedContext->SetOutputConfig(expectedConfig,expectedSep);
        assert(result==(platformError==0) && platformCalls==1 && updates==int(result));
        assert(callbacks==int(platformError && !prior && cb));
        assert(CODA_Error==(prior?123:platformError));
        if(result) flags|=0x8e02;
        std::memcpy(before+0xa4,&flags,sizeof(flags));
        assert(!std::memcmp(before,obj,sizeof(before)));
        ++cases;
    }
    assert(cases==1440);std::puts("00c3da00_TEST PASS 1440");return 0;
}
