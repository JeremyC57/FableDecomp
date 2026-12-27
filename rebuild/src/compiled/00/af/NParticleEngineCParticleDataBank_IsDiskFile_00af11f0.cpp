// NParticleEngine::CParticleDataBank::IsDiskFile(unsigned long, unsigned long) -- no entry is a file of its own
// Leaf: ?IsDiskFile@CParticleDataBank@NParticleEngine@@MAE_NKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF11F0. Slot 17 of class table 0x0129F38C.
// Class (account C, 2026-12-27): engine/NParticleEngine_CParticleDataBank.h (was a local model).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/NParticleEngine_CParticleDataBank.h"

namespace NParticleEngine {

bool CParticleDataBank::IsDiskFile(unsigned long, unsigned long)
{
    return false;
}
}
