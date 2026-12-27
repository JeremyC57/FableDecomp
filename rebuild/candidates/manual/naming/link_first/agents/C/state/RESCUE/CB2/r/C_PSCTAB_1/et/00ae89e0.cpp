// Behaviour test for 0x0000AE89E0, NParticleEngine::CParticleEmitterDatabase::GetEmitterTemplate(long, bool): with a bank the emitter info gives the
// template and handle 0 gives null; without a bank the map is searched.
// The function comes from the row's object file; the functions of the bank, the emitter info and (in the first overload) the counted pointer's destructor are stubs here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CPARTICLEEMITTERINFO_GETEMITTERTEMPLATE
#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE
#include "engine/CCountedPointer.h"
#include "engine/NParticleEngine_CParticleDataBank.h"
#include "engine/CParticleEmitterDatabase.h"
#include <cstdio>
#include <cstring>
using namespace NParticleEngine;

static CParticleEmitter* const Loaded = (CParticleEmitter*)0x5678;
static CParticleEmitter* const First = (CParticleEmitter*)0x10;
static CParticleEmitter* const Second = (CParticleEmitter*)0x20;
static unsigned long g_index = 0;
static int g_infos = 0, g_force = -1, g_released = 0;
static bool g_have = true;
static int g_info;
static CCPPointerInfo g_count(1, 0, 0);

CParticleEmitterInfo* CParticleDataBank::GetParticleEmitterInfo(unsigned long index) { ++g_infos; g_index = index; return (CParticleEmitterInfo*)&g_info; }
bool CParticleEmitterInfo::GetEmitterTemplate(CCountedPointer<CParticleEmitter>& emitter_template, bool force_load)
{
    g_force = force_load;
    if (!g_have || (void*)this != (void*)&g_info) return false;
    emitter_template.Data = Loaded; emitter_template.Info = &g_count; ++g_count.RefCount;
    return true;
}
template<> CCountedPointer<CParticleEmitter>::~CCountedPointer() { ++g_released; if (Info) --Info->RefCount; }

struct Entry { long Key; CParticleEmitter* Data; void* Info; };

int main()
{
    static unsigned long memory[(sizeof(CParticleEmitterDatabase) + 3) / 4];
    Entry entries[2] = { { 2, First, 0 }, { 5, Second, 0 } };
    CParticleEmitterDatabase& db = *(CParticleEmitterDatabase*)memory;
    void** field = (void**)memory;
    field[0x28 / 4] = entries; field[0x2c / 4] = entries + 2; field[0x30 / 4] = entries + 2;
    bool ok = sizeof(Entry) == 12 && sizeof(CParticleEmitterDatabase) == 0x4c;
    // no bank: the map
    ok = ok && db.GetEmitterTemplate(2, false) == First && db.GetEmitterTemplate(5, true) == Second;
    ok = ok && !db.GetEmitterTemplate(3, false) && !db.GetEmitterTemplate(9, false) && !db.GetEmitterTemplate(0, false) && g_infos == 0;
    // a bank: the emitter info of the handle; the local pointer gives its reference back
    field[0x38 / 4] = (void*)0x1000;
    ok = ok && db.GetEmitterTemplate(7, true) == Loaded && g_index == 7 && g_force == 1 && g_infos == 1 && g_count.RefCount == 1;
    g_have = false;
    ok = ok && !db.GetEmitterTemplate(8, false) && g_index == 8 && g_force == 0 && g_infos == 2 && g_count.RefCount == 1;
    g_have = true;
    // handle 0 with a bank gives null and asks nobody
    ok = ok && !db.GetEmitterTemplate(0, true) && g_infos == 2 && g_released == 2;
    if (!ok) { std::printf("00ae89e0_TEST FAIL\n"); return 1; }
    std::printf("00ae89e0_TEST PASS\n");
    return 0;
}
