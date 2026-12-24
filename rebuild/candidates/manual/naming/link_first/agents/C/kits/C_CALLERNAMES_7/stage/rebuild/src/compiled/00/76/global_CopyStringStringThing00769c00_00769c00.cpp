// std::__copy(const AttackParticleAndEndPoints*, const AttackParticleAndEndPoints*, AttackParticleAndEndPoints*, const random_access_iterator_tag&, int*)
// Leaf: ??$__copy@PBUAttackParticleAndEndPoints@@PAU1@H@std@@YIPAUAttackParticleAndEndPoints@@PBU1@0PAU1@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00769C00, length 108 bytes (+ int3 padding).
// Name: by form (STLport 4.6 _algobase.h template instance; its landed caller 0x0076B320 binds this spelling); no PDB name set has it.
// STLport random-access __copy, /Gr TU (__fastcall: first in ecx, last in edx, result + the tag reference + the distance pointer on
// the stack, `ret 0Ch`); the count is last - first, counted down; the advanced result is returned.
// Element (Ego_r.pdb): AttackParticleAndEndPoints, 0x18 bytes = StartDummy, EndDummy (CCharString::operator= 0x0099EFB0), ParticleType,
// PeriodicFrames, CIntelligentPointer<CThing> ParticleEffect +0x10 (SetPItem(other.GetPItem()), 0x00A01B50 / 0x00A01B90).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/AttackParticleAndEndPoints.h"
template AttackParticleAndEndPoints* __fastcall std::__copy(const AttackParticleAndEndPoints*, const AttackParticleAndEndPoints*, AttackParticleAndEndPoints*, const std::random_access_iterator_tag&, int*);
