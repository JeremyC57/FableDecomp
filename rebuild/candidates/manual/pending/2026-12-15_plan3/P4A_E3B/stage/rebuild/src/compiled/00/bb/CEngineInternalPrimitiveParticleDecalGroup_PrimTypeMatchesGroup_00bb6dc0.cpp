// CEngineInternalPrimitiveParticleDecalGroup::PrimTypeMatchesGroup(long) -- true for primitive type 0x19: `cmp [esp+4],19h ; sete al ; ret 4`
// Leaf: ?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleDecalGroup@@UAE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BB6DC0, 15 bytes; vftable 0x012A5A54 slot 29 (retail RTTI .?AVCEngineInternalPrimitiveParticleDecalGroup@@).
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleDecalGroup@@UAE_NJ@Z (Ego_r +
//   FableWin name sets; the virtual of engine/CEngineInternalPrimitiveParticleDecalGroup.h under FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29,
//   preamble of the landed 0x00BB6D70). Was the free stdcall stand-in _CEngineInternalPrimitiveParticleDecalGroup_PrimTypeMatchesGroup@4.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_NO_CONTAINERS
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#include "engine/CEngineInternalPrimitiveParticleDecalGroup.h"
bool CEngineInternalPrimitiveParticleDecalGroup::PrimTypeMatchesGroup(long type) { return type == 0x19; }
