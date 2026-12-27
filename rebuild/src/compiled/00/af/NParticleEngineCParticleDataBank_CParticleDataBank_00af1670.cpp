// NParticleEngine::CParticleDataBank::CParticleDataBank() -- the two bases, an empty emitter array, the graphic and mesh symbol maps; resources are unloaded without delay and may take 64 KB
// Leaf: ??0CParticleDataBank@NParticleEngine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF1670, 103 bytes.
// Callees: CBankFileAsync() 0x009D5F80, CResourceBank() 0x009FC5F0, CSymbolMap() 0x009E5200 (x2), CResourceList::SetMaximumMemory 0x009FC520.
// Shape: the table of the CResourceBank part (0x0129F380, +0x164) is stored before the primary one (0x0129F38C). The body sets
//   ResourceList.UnloadDelay (+0x34 of the list) to 0; its setter SetResourceUnloadDelay stands in particle_data_bank.obj of FableWin.pdb.
// Class (account C, 2026-12-27): engine/NParticleEngine_CParticleDataBank.h; the object writes both class tables whole.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCE_SET_MAXIMUM_PASS33
#define FABLE_RETAIL_CRESOURCELIST_SETRESOURCEUNLOADDELAY
#include "engine/NParticleEngine_CParticleDataBank.h"

namespace NParticleEngine {

CParticleDataBank::CParticleDataBank()
{
    GetResourceList().SetResourceUnloadDelay(0);
    GetResourceList().SetMaximumMemory(0x10000);
}
}
