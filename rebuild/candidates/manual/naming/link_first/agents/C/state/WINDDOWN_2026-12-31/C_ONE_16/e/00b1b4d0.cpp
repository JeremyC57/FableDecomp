// CEnginePrimitiveParticleDecalGroup::CEnginePrimitiveParticleDecalGroup(decal bank, landscape decal, blend mode, blend operation, stencil cube height, flags)
// Leaf: ??0CEnginePrimitiveParticleDecalGroup@@QAE@J_NW4EEnginePrimitiveBlendMode@@W4EEnginePrimitiveBlendOp@@MK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B1B4D0, 260 bytes.
// Name: FableWin.pdb. Caller: 0x00B1B710.
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#include "engine/CEnginePrimitiveParticleDecalGroup.h"
// Fidelity: scaffolding, not retail: makes the compiler write the pick-any constructor of the header; internal to this TU, never called.
namespace { void MakeGroups() { CEnginePrimitiveParticleDecalGroup groups[2] = { CEnginePrimitiveParticleDecalGroup(0, false, (EEnginePrimitiveBlendMode)0, (EEnginePrimitiveBlendOp)0, 0.0f, 0), CEnginePrimitiveParticleDecalGroup(0, false, (EEnginePrimitiveBlendMode)0, (EEnginePrimitiveBlendOp)0, 0.0f, 0) }; } }
