#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#define FABLE_RETAIL_CODA_OUTPUT_CONFIG
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/SoundPosition.h"

#include "../tests/00/c1/PositionalAudioManagerFixture.inc"

PKCCriticalSection g_soundLock, g_settingsLock;
PKCCriticalSection::PKCCriticalSection() {}
PKCCriticalSection::~PKCCriticalSection() {}
static unsigned entered, left, depth, updates, outputs;
static PKCCriticalSection* wantedLock;
static CAudioResources* expectedResource;
static COUTPUTCONFIG outputMode;
static bool requested;

PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) : m_pSection(section), m_tick(0) {
    assert(section==wantedLock && depth==0);
    ++entered; ++depth;
}
PKCProtectionInstance::~PKCProtectionInstance() {
    assert(m_pSection==wantedLock && depth==1);
    ++left; --depth;
}
extern "C" int FABLE_STDCALL CODA_SetOutputConfig(COUTPUTCONFIG config, int separation) {
    assert(separation==0);
    outputMode=config; ++outputs;
    return 1;
}
void CAudioResources::Tick() { std::abort(); }
CAudioResources::CAudioResources(void* manager, void*) : PManager(static_cast<CSoundEventManager*>(manager)) {}
void CAudioResources::UpdateSourcePositions() { assert(this==expectedResource && depth==1); ++updates; }
int main() {
    CSoundEventManager manager;
    CAudioResources resource(&manager,0);
    expectedResource=&resource; manager.Resources=&resource;
    for(int seed=0;seed<64;++seed) for (int from=0;from<2;++from) for (int to=0;to<2;++to) {
        entered=left=depth=updates=outputs=0;
        requested=to!=0;
        resource.m_14=seed;
        resource.SourcePositionsEnabled=(seed&1)!=0;
        resource.Headphones=from!=0;
        manager.HemisphereMirroringEnabled=from!=0;
        wantedLock=&g_soundLock;
        resource.SetHeadphones(requested);
        assert(resource.Headphones==requested && outputs==unsigned(from!=to) && entered==outputs && updates==outputs);
        if(outputs) assert(outputMode==(requested?C_OUTPUT_HEADPHONES:C_OUTPUT_STEREO));
        assert(!depth && entered==left && resource.m_14==seed);
        assert(resource.SourcePositionsEnabled==((seed&1)!=0));
    }
    std::puts("00c1c620_TEST PASS"); return 0;
}
