// Leaf: ?Update@CEngineInternalPrimitiveParticleDecalGroup@@UAEXABVCEnginePrimitive@@K@Z
// CEngineInternalPrimitiveParticleDecalGroup::Update(const CEnginePrimitive&, unsigned long) -- take the frame flags and copy the decal group's settings
// NF560 (2026-11-30, NF554-1 slot-named row; NF557 B2's recipe): onto engine/CEngineInternalPrimitiveParticleDecalGroup.h (FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
//   declares the virtual Update; typed members DecalBankIndex +0xAC .. LandscapeDecal +0xC0) with the source's PDB class engine/CEnginePrimitiveParticleDecalGroup.h
//   (DecalBankIndex +0x0C .. LandscapeDecal +0x20); Ego_r.pdb / FableWin.pdb ?Update@CEngineInternalPrimitiveParticleDecalGroup@@UAEXABVCEnginePrimitive@@K@Z, retail
//   `ret 8`. Was the row-local stand-in ?Update@CEngineInternalPrimitiveParticleDecalGroup@@QAEXABUP@@K@Z (struct P by offset).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_NO_CONTAINERS
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#include "engine/CEngineInternalPrimitiveParticleDecalGroup.h"
#include "engine/CEnginePrimitiveParticleDecalGroup.h"
void CEngineInternalPrimitiveParticleDecalGroup::Update(const CEnginePrimitive& primitive, unsigned long flags)
{
    const CEnginePrimitiveParticleDecalGroup& group = static_cast<const CEnginePrimitiveParticleDecalGroup&>(primitive);
    EnginePrimitiveFlags = flags;
    DecalBankIndex = group.DecalBankIndex;
    Flags = group.Flags;
    BlendMode = group.BlendMode;
    BlendOp = group.BlendOp;
    StencilCubeHeight = group.StencilCubeHeight;
    LandscapeDecal = group.LandscapeDecal;
}
