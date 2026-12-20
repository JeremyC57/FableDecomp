// NCameraModes::CPhysicsTargetModelGoTo::GetType() const -- the sub-component type: SUBCOMPONENT_PHYSICS_GOTO
// Leaf: ?GetType@CPhysicsTargetModelGoTo@NCameraModes@@UBE?AW4ESubComponentType@2@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084FD10, oracle length 6 bytes: mov eax,1 ; ret (vtable slot 2 of the GoTo target models).
// Name (LF6 link-first, HOLDS line 0084fd10, MC3_CAMGOTO_1 NAME_FIXES): FableWin.pdb 0x0288C6F0 (one PDB set)
//   ?GetType@CPhysicsTargetModelGoTo@NCameraModes@@UBE?AW4ESubComponentType@2@XZ (StatGetType 0x0288C710 returns the same constant).
//   Was a gap-scan constant-return member on a placeholder class, a spelling 130+ other rows also define (group 1 collision).
// Form: the out-of-line virtual on the shared engine/NCameraModes_CPhysicsLeaf.h declaration (CYLINDER branch); ESubComponentType from
//   engine/NCameraModes_Types.h (Ego_r TPI 0x3c132: SUBCOMPONENT_PHYSICS_GOTO = 1).
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#include "engine/NCameraModes_Types.h"
#include "engine/NCameraModes_CPhysicsLeaf.h"
NCameraModes::ESubComponentType NCameraModes::CPhysicsTargetModelGoTo::GetType() const
{
    return SUBCOMPONENT_PHYSICS_GOTO;
}
