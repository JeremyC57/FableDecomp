// Behaviour test for 0x00AF1550 CParticleEmitterInfo::BeginLoading(): a record without data gets a new CEmitterData that knows its owner, and
// its loading starts once; a record that has data stays as it is. Linked with the row's object; the callees below record the calls.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WAITUNTILFINISHED
#define FABLE_RETAIL_CPARTICLEEMITTERINFO_GETEMITTERTEMPLATE
#include "engine/CBankFileAsyncData.h"
#include "engine/NParticleEngine_CParticleEmitterInfo.h"
#include <cstdio>
#include <cstdlib>
using namespace NParticleEngine;
typedef CParticleEmitterInfo::CEmitterData CEmitterData;

static int g_made = 0, g_loads = 0;
static CEmitterData* g_loaded = 0;
static CParticleEmitterInfo* g_owner = 0;

CResource::CResource() { ++g_made; }
CResource::~CResource() { }
bool CResource::UnloadResource() { std::abort(); return false; }
unsigned long CResource::GetUnloadableMemory() const { std::abort(); return 0; }
bool CResource::IsResourceLoaded() const { std::abort(); return false; }
void CResource::OnResourceLoaded() { std::abort(); }
bool CResource::CanAbortResourceLoad(long) const { std::abort(); return false; }
void CResource::OnResourceLoadAborted() { std::abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { std::abort(); return 0; }
void CResource::ResetDebugMemoryInUse() { std::abort(); }
void CIVCountedPointeeBase::Delete() const { std::abort(); }
template<> CCountedPointer<CBankFileAsyncData>::~CCountedPointer() { }
template<> CCountedPointer<CParticleEmitter>::~CCountedPointer() { }
bool CBankFileAsyncData::IsFinished() const { std::abort(); return false; }
bool CBankFileAsyncData::WaitUntilFinished() { std::abort(); return false; }
bool CEmitterData::UnloadResource() { std::abort(); return false; }
void CEmitterData::BuildEmitterTemplate() { std::abort(); }
void CEmitterData::BeginLoading() { ++g_loads; g_loaded = this; g_owner = Owner; }

int main()
{
    CParticleEmitterInfo& info = *new CParticleEmitterInfo;   // never destroyed: the data object has no reference of its own
    info.BeginLoading();
    CEmitterData* data = *(CEmitterData**)&info;   // Data, the first member
    if (data == 0 || g_made != 1 || g_loads != 1 || g_loaded != data || g_owner != &info
        || data->FileData.Data != 0 || data->EmitterTemplate.Data != 0) { std::printf("00af1550_TEST FAIL new data\n"); return 1; }
    info.BeginLoading();
    if (*(CEmitterData**)&info != data || g_made != 1 || g_loads != 1) { std::printf("00af1550_TEST FAIL data kept\n"); return 1; }
    std::printf("00af1550_TEST PASS\n");
    return 0;
}
