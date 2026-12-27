// NParticleEngine::CParticleDataBank::PrepareDataForInclusion(...) -- does nothing in the game
// Leaf: ?PrepareDataForInclusion@CParticleDataBank@NParticleEngine@@MAEXKABV?$CArray@VCCharString@@@@KKAAVCDataOutputStream@@1@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF1200, a plain `ret 18h` (six argument words). Slot 20 of class table 0x0129F38C, the last one: both
//   PDBs give this function a parameter list of six words, CBankFile's function of that name (slot 16, 0x009CC9F0) has seven.
// Class (account C, 2026-12-27): engine/NParticleEngine_CParticleDataBank.h (was a local model).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/NParticleEngine_CParticleDataBank.h"

namespace NParticleEngine {

void CParticleDataBank::PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, unsigned long, CDataOutputStream&, CDataOutputStream&)
{
}
}
