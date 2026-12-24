// CObjectAugmentationParticleSet::CObjectAugmentationParticleSet(const CObjectAugmentationParticleSet& other) -- memberwise copy constructor: the period and the four particle-effect indices, then the start and end point name arrays
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EC46D, length 67 bytes (`ret 4`, eax = this). Callee: the
// CArray<CDefString> copy constructor @ 0x004EC4B0 (manifest "VectorAppendRange"), twice; the twin @ 0x004E4D3B calls another copy of the CArray constructor
// (the inline copy constructor is emitted once per module).
// Layout from the PDB: PeriodSecs +0x00 (float), ParticleEffect +0x04, ParticleEffectToBlendTo +0x08,
// AttackParticleEffect +0x0C, AttackParticleEffectToBlendTo +0x10, StartPoint +0x14 and EndPoint +0x20 (CArray<CDefString>,
// 12 bytes in retail: the PDB's 16-byte arrays put EndPoint at +0x24). Shape: a size-optimised module (#pragma
// optimize("s", on)): every scalar member goes through eax in declaration order (the speed build rotates eax/ecx/edx);
// the last array's source address is formed with `add edi,20h` (the argument register is dead afterwards).
// Leaf: ??0CObjectAugmentationParticleSet
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "engine/CObjectAugmentationParticleSet.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

CObjectAugmentationParticleSet::CObjectAugmentationParticleSet(const CObjectAugmentationParticleSet& other)
    : PeriodSecs(other.PeriodSecs), ParticleEffect(other.ParticleEffect), ParticleEffectToBlendTo(other.ParticleEffectToBlendTo),
      AttackParticleEffect(other.AttackParticleEffect), AttackParticleEffectToBlendTo(other.AttackParticleEffectToBlendTo), StartPoint(other.StartPoint),
      EndPoint(other.EndPoint)
{
}
