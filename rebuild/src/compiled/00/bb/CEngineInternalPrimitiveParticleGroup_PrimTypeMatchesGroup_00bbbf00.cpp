// CEngineInternalPrimitiveParticleGroup::PrimTypeMatchesGroup(long type) -- true when the primitive type is one of the eight particle-group
//   member types (0x18, 0x1c, 0x1a, 0x1b, 0x1d, 7, 0x14, 0x1e)
// Leaf: ?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleGroup@@UAE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BBBF00, length 57 bytes (64 with padding), vtable 0x012A59D4 slot 29, `ret 4`.
// NF557 (2026-11-30, NF554-1 slot-named row): ported onto engine/CEngineInternalPrimitiveParticleGroup.h (declaration line 86, virtual,
//   opt-in _RTTI_SLOTS) with the preamble of the landed override CEngineInternalPrimitiveParticleSpriteTrailGroup::PrimTypeMatchesGroup
//   0x00BBDDB0; Ego_r.pdb / FableWin.pdb ?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleGroup@@UAE_NJ@Z. Second check: Ego_r's twin
//   0x00A71620 is the same 21 instructions with the same eight constants and the same full-register result (`xor eax,eax` / `mov eax,1`)
//   under the PDB's bool return. Was the row-local non-virtual ?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleGroup@@QAEJJ@Z.
// Shape: the eight compares are in source order (an `||` chain, not a switch, which VC would sort), returned as the expression itself:
//   VC7.1 materialises it in a full register (an if / return true form gives `xor al,al` / `mov al,1`, 54 bytes); `this` is unused.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_DECLS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_SLOTS
#include "engine/CEngineInternalPrimitiveParticleGroup.h"

bool CEngineInternalPrimitiveParticleGroup::PrimTypeMatchesGroup(long type)
{
    return type == 0x18 || type == 0x1c || type == 0x1a || type == 0x1b ||
           type == 0x1d || type == 7 || type == 0x14 || type == 0x1e;
}
