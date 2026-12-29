#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#define FABLE_RETAIL_CODA_OUTPUT_CONFIG
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/SoundPosition.h"

#define FABLE_TEST_WORLD_ENABLED
#include "../tests/00/c1/PositionalAudioManagerFixture.inc"

PKCCriticalSection g_soundLock, g_soundSystemLock;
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
void CAudioResources::SetHeadphones(bool enabled) { assert(this==expectedResource && enabled==requested && depth==1); ++updates; }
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
        wantedLock=&g_soundSystemLock;
        LHA::CEngine::EOutputConfigs selection=to?LHA::CEngine::E_OUTPUT_CONFIG_HEADPHONES:LHA::CEngine::E_OUTPUT_CONFIG_SPEAKERS;
        assert(manager.SetOutputConfig(selection)==0);
        assert(entered==1 && updates==1 && !outputs && manager.HemisphereMirroringEnabled==(from!=0));
        assert(!depth && entered==left && resource.m_14==seed);
        assert(resource.SourcePositionsEnabled==((seed&1)!=0));
    }
    std::puts("00c10d40_TEST PASS"); return 0;
}
