// NParticleEngine::CParticleDataBank::CParticleDataBank() -- bank-file and resource-bank bases, empty emitter array, the graphic/mesh symbol maps; resource list reset with a 64 KB budget
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF1670, length 103 bytes (padded to 112).
// Leaf: ??0CParticleDataBank
// Callees: CBankFile::CBankFile() @ 0x009D5F80, CResourceBank::CResourceBank() @ 0x009FC5F0, CSymbolMap::CSymbolMap()
// @ 0x009E5200 (x2; manifest label "CParticleUpdateParameters" is propagated), CResourceList::SetMaximumMemory(unsigned long)
// @ 0x009FC520 (stores +0x28 and tail-calls the trim at 0x009FC210).
// Layout: retail CBankFile is 0x164 bytes (PDB 0x174), so the CResourceBank base sits at +0x164 (secondary vtable
// 0x0129F380, 0x7c bytes as in the PDB: ResourceList +4, LoadingQueue +0x40); ParticleEmitters (12-byte CArray)
// +0x1e0, GraphicSymbols +0x1ec, MeshSymbols +0x210 (CSymbolMap 0x24 bytes in retail). Primary vtable 0x0129F38C.
// Shape: two bases (both ctors out of line; the secondary vtable is stored before the primary), the CArray modelled as
// STLport _Vector_base with the _STLP_alloc_proxy end member (puts the `lea ecx` before the third zero store), its inline
// zeroing ctor, then the body: ResourceList's +0x34 word cleared and SetMaximumMemory(0x10000).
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
