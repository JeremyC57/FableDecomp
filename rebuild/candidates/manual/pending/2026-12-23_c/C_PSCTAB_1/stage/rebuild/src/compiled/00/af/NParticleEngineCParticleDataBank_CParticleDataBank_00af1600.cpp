// NParticleEngine::CParticleDataBank::~CParticleDataBank() -- destroys the mesh and graphic symbol maps and the particle-emitter array, then the CResourceBank base and the CBankFileAsync base
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF1600, length 104 bytes (+ int3 padding).
// Identity: it stores class table 0x0129F38C (RTTI .?AVCParticleDataBank@NParticleEngine@@) at +0 and 0x0129F380 at +0x164, the CResourceBank part.
// Callees: ~CSymbolMap 0x006FD040 twice, std::__destroy_aux 0x00AF1D90 for the array's elements, free 0x00BFEA14, ~CResourceBank 0x009FC690
//   and ~CBankFileAsync 0x009D6490.
// Shape: an empty body; the members go in reverse order (MeshSymbols +0x210, GraphicSymbols +0x1ec, ParticleEmitters +0x1e0), then the bases.
// Class (account C, 2026-12-27): engine/NParticleEngine_CParticleDataBank.h; the object writes both class tables whole (21 slots and 1).
// Leaf: ??1CParticleDataBank@NParticleEngine@@UAE@XZ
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
