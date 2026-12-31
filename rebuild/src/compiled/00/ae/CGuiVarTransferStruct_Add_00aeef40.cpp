// Leaf: ?AddParticleSystem@CParticleEmitter@NParticleEngine@@QAEXPAVCParticleSystem@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEEF40, length 146 bytes (padded to 160).
// Callees: operator new @ 0x00BFEA1A (the 12-byte count block, null-checked), the per-type deleter @ 0x00AF0710 stored in
//          the block, the counted-pointer vector's reallocating insert @ 0x00AF0FA0 (position, value by reference, the
//          empty tag, count 1, true), operator delete @ 0x00BFE9BC.
// CParticleEmitter::AddParticleSystem(CParticleSystem* system): takes the system into the list ParticleSystems (+0x08) as a counted pointer.
// Name: the only caller is CParticleEmitter::DatabaseCopy 0x00AEEFE0, and DeleteData 0x00AF0710 is that of CParticleSystem (its table has 0x00AF0710).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_ADDPARTICLESYSTEM_ONE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // the growth path stays a call, as in Fable.exe
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include <new>
#include "engine/CParticleEmitter.h"
#include "engine/CParticleSystem.h"
#include "stlport/fable_containers.h"
namespace NParticleEngine {
void CParticleEmitter::AddParticleSystem(CParticleSystem* system)
{
    ParticleSystems.push_back(CCountedPointer<CParticleSystem>(system));
}
}
