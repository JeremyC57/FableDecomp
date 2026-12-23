#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_CODA_OUTPUT_CONFIG
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/SoundPosition.h"
#include "engine/CodaCaps.h"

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
static unsigned expectedCall, device;
static int voice;
extern "C" void FABLE_STDCALL CODA_GetOutputConfig(COUTPUTCONFIG* config,int* separation) { assert(expectedCall++==0); *config=(COUTPUTCONFIG)device; *separation=777; }
extern "C" void FABLE_STDCALL CODA_SetCoordinateSystem(CCOORDINATES coords) { assert(expectedCall++==1 && coords==C_COORDS_LHS); }
extern "C" void FABLE_STDCALL CODA_GetCaps(_CCAPS* out) {
    assert(expectedCall==2 || expectedCall==3); ++expectedCall; std::memset(out,0xa5,sizeof(*out));
}
extern "C" void FABLE_STDCALL CODA_SetMacroFXFactor(float factor) { assert(expectedCall++==4 && factor==0.0f && outputs==1); }
extern "C" CHANDLE FABLE_STDCALL CODA_ListenerCreate() { assert(expectedCall++==5); return &voice; }
void CAudioResources::Init() { assert(expectedCall++==6); }
int main() {
    CSoundEventManager manager;
    for (device=0;device<256;++device) for (int stream=0;stream<2;++stream) {
        expectedCall=outputs=0;
        void* selected=stream?static_cast<void*>(&manager):0;
        CAudioResources value(&manager,selected);
        assert(value.PManager==&manager && value.m_pStream==selected && !value.m_pBuffer);
        assert(value.m_pVoice==&voice && value.Headphones && (value.SourcePositionsEnabled==(device==1 || device==2 || device==4)));
        assert(expectedCall==7 && outputs==1 && outputMode==C_OUTPUT_HEADPHONES);
    }
    std::puts("00c1c700_TEST PASS 512");return 0;
}
