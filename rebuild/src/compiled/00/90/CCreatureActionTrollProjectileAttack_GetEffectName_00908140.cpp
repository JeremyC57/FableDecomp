// CCreatureAction_TrollProjectileAttack::GetEffectName(CCharString&) const -- the effect name: name = "HIT_GROUND" (the out-of-line CCharString::operator=(const char*)), returns true
// Leaf: ?GetEffectName@CCreatureAction_TrollProjectileAttack@@MBE_NAAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00908140, 19 bytes, thiscall, `ret 4`. Identity: slot 82 of the CCreatureAction_TrollProjectileAttack vftable 0x0128E3AC
//   (overrides ?GetEffectName@CCreatureAction_TrollWhackGroundBase@@MBE_NAAVCCharString@@@Z 0x00907FA0).
// Name: Ego_r.pdb 0x0092EA90 + FableWin.pdb 0x02B41BA0 ?GetEffectName@CCreatureAction_TrollProjectileAttack@@MBE_NAAVCCharString@@@Z (protected virtual const).
// Callee: ??4CCharString@@QAEABV0@PBD@Z 0x0099EFE0 (bound); the literal "HIT_GROUND" at 0x0128E39C.
// Port + respell (agent BEH49, 2026-12-07, run uTP): was the made-up extern "C" __stdcall _CCreatureAction_TrollProjectileAttack_GetEffectName@4 over a stand-in result struct
//   (in no PDB set); now the member on engine/CCreatureAction_TrollProjectileAttack.h (FABLE_RETAIL_CCREATUREACTION_TROLLPROJECTILEATTACK_VIRTUAL_MODEL, which declares it).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CLASS
#define FABLE_RETAIL_CCREATUREACTION_TROLLPROJECTILEATTACK_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_TrollProjectileAttack.h"

bool CCreatureAction_TrollProjectileAttack::GetEffectName(CCharString& name) const
{
    name = "HIT_GROUND";
    return true;
}
