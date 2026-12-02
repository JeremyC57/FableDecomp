// Leaf: ?EAXSet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CCODAEAX_VOICE_SET_PASS30
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CSalBaseVoice.h"
#include "engine/CCodaContext.h"
#include "engine/CCodaEAX.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool software;
static unsigned int checks;
extern "C" void __cdecl CodaFree(void* p) { free(p); }
CCodaObjectBase::~CCodaObjectBase() {}
CCodaObject::~CCodaObject() {}
int CSalVoice::Create(const CCodaSource *) { return 0; }
int CSalVoice::SetBuffer(const CCodaSource *) { return 0; }
void CSalVoice::Release() {}
bool CSalVoice::IsSoftware() const { ++checks; return software; }
bool CSalVoice::Is3D() const { return 0; }
bool CSalVoice::IsCreated() const { return 0; }
unsigned int CSalVoice::PlayBuffer(const CCodaSource *) { return 0; }
unsigned int CSalVoice::PlayQueue(CCodaSource *,CREFTIME ) { return 0; }
unsigned int CSalVoice::Update(CCodaSource *,CREFTIME ) { return 0; }
unsigned int CSalVoice::Resume(CREFTIME ) { return 0; }
bool CSalVoice::Stop(CREFTIME ) { return 0; }
void CSalVoice::ReleaseEnvelopes(CREFTIME ) {}
unsigned int CSalVoice::GetPlayCursor() const { return 0; }
void CSalVoice::SetPlayCursor(unsigned int ) {}
int CSalVoice::EAXSet(const _GUID *,int ,void * ,int ) { return 0; }
int CSalVoice::EAXGet(const _GUID *,int ,void * ,int ) { return 0; }
CSalVoice::~CSalVoice() {}
CSalBaseVoice::~CSalBaseVoice() {}
bool CSalBaseVoice::IsCreated() const { return 0; }
int CSalBaseVoice::Create(const CCodaSource *) { return 0; }
int CSalBaseVoice::SetBuffer(const CCodaSource *) { return 0; }
void CSalBaseVoice::Release() {}
unsigned int CSalBaseVoice::PlayBuffer(const CCodaSource *) { return 0; }
unsigned int CSalBaseVoice::Resume(CREFTIME ) { return 0; }
void CSalBaseVoice::ReleaseEnvelopes(CREFTIME ) {}
int CSalBaseVoice::EAXGet(const _GUID *,int ,void * ,int ) { return 0; }
void CSalBaseVoice::InitPlay() {}
void CSalBaseVoice::SetPlayBuffer(const CSalBuffer &,bool ) {}

CCodaContext CODA;
static CCodaEAX* manager;
static EAXSOURCE_tag* expectedSource;
static unsigned int expectedProperty, expectedSize;
static void* expectedValue;
static int result;
static unsigned int calls;
int CCodaEAX::SetEAX4Source(unsigned int property, void* value, unsigned int bytes, EAXSOURCE_tag* source) {
    assert(this == manager && property == expectedProperty && bytes == expectedSize);
    assert(value == expectedValue && source == expectedSource); ++calls; return result;
}
int main() {
    CSalBaseVoice voice; CCodaEAX eax;
    manager = &eax;
    memcpy(reinterpret_cast<char*>(&CODA)+0x18, &manager, sizeof(manager));
    EAXSOURCE_tag record;
    int value = 4;
    unsigned int expectedCalls = 0, total = 0;
    for (unsigned int flags=0; flags<8; ++flags) {
        for (unsigned int n=0; n<32; ++n) {
            software = (flags & 1) != 0;
            expectedValue = (flags & 2) ? &value : 0;
            expectedSource = (flags & 4) ? &record : 0;
            memcpy(reinterpret_cast<char*>(&voice)+0x50, &expectedSource, sizeof(expectedSource));
            expectedProperty = n % 2 ? n : n | 0x80000000u;
            expectedSize = n*11; result = int(n)-14;
            int got = voice.EAXSet(0, int(expectedProperty), expectedValue, int(expectedSize));
            if (software) ++expectedCalls;
            assert(got == (software ? result : -9));
            assert(calls == expectedCalls && checks == ++total);
        }
    }
    puts("00c597e0_TEST PASS"); return 0;
}
