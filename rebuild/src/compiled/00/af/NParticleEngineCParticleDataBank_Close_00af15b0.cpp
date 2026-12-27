// NParticleEngine::CParticleDataBank::Close() -- drop every emitter record, then close the bank file
// Leaf: ?Close@CParticleDataBank@NParticleEngine@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF15B0, 69 bytes. Slot 5 of class table 0x0129F38C.
// Callees: std::__copy 0x00AF1CE0 and std::__destroy_aux 0x00AF1D90 (vector::clear(), which is erase(begin(), end())), CBankFile::Close
//   0x009CE360 (not the function of CBankFileAsync, 0x009D58A0).
// Class (account C, 2026-12-27): engine/NParticleEngine_CParticleDataBank.h (was a local model with the two container functions written out).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/NParticleEngine_CParticleDataBank.h"

namespace NParticleEngine {

void CParticleDataBank::Close()
{
    ParticleEmitters.clear();
    CBankFile::Close();
}
}
