// NParticleEngine::CParticleDataBank::~CParticleDataBank() -- destroys the mesh and graphic symbol maps and the particle-emitter array, then the secondary base and the CBankFile base
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF1600, length 104 bytes (+ int3 padding).
// Identity: the dtor stores vtable 0x0129F38C (NParticleEngine::CParticleDataBank, rtti-vtables.tsv) at +0 and the secondary base's
// vtable 0x0129F380 at +0x164; the catalog label "CTCInventoryStats::~CTCInventoryStats" is propagated.
// Callees: CSymbolMap::~CSymbolMap @ 0x006FD040 (manifest "~CPatchTesselationEdgeStrip", propagated) twice, the LTCG `__fastcall`
// element-range destroy @ 0x00AF1D90 (ecx = first, edx = last, the type-tag temporary by reference), the array storage freed by
// 0x00BFEA14, the secondary base's dtor @ 0x009FC690 and CBankFile's dtor @ 0x009D6490.
// Shape: members destroy in reverse order (MeshSymbols +0x210, GraphicSymbols +0x1EC, ParticleEmitters +0x1E0) before the bases
// (secondary at +0x164, then CBankFile); the emitter array's inline dtor passes an empty tag temporary (`lea eax,[esp+0Bh]`).
// Layout: Ego_r.pdb CParticleDataBank ParticleEmitters / GraphicSymbols / MeshSymbols (+596/+612/+656) sit at retail
// +0x1E0/+0x1EC/+0x210 (retail CBankFile 0x164 bytes, 12-byte array, 36-byte symbol maps).
// Leaf: ??1CParticleDataBank
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/NParticleEngine_CParticleDataBank.h"

namespace NParticleEngine {

CParticleDataBank::~CParticleDataBank()
{
}
}
