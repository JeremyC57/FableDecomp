// CCreatureAction_UnsheatheWeapons::FinishAction() -- perform the action if it never ran (virtual slot 3 PerformAction), then the combat action's FinishAction
// Leaf: ?FinishAction@CCreatureAction_UnsheatheWeapons@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B69D0, 27 bytes: push esi ; mov esi,ecx ; call 0x006925A0 ; test al,al ; jne ; mov eax,[esi] ;
//   mov ecx,esi ; call [eax+0Ch] ; mov ecx,esi ; pop esi ; jmp 0x00859A20 (vftable slot 4; header VIRTUAL_MODEL declares PerformAction (slot 3, 0x008B7BA0) and FinishAction (slot 4)).
// Callees: CCreatureActionBase::HasPerformedAction() const 0x006925A0 (?HasPerformedAction@CCreatureActionBase@@QBE_NXZ, Ego_r + FableWin;
//   CCreatureActionBase.h `_HASPERFORMEDACTION`), this's virtual slot 3 PerformAction (+0x0C), CCombatActionBase::FinishAction() 0x00859A20
//   (?FinishAction@CCombatActionBase@@MAEXXZ, protected; CCombatActionBase.h `_FINISHACTION`). The landed 0x008BF500 / 0x008B6A20 shape.
// Port + respell (agent BEH41, uFA: the 0x00859A20 made-up binder forms): was ?FinishAction@CCreatureAction_UnsheatheWeapons_Methods@@UAEXXZ (a made-up `_Methods` wrapper over the header class with three placeholder virtuals, calling the free stand-ins ?UnsheatheWeapons_CheckPredicate@@YI_N... (0x006925A0) and ?UnsheatheWeapons_BaseFinishAction@@YIX... (0x00859A20)); now the PDB member
//   ?FinishAction@CCreatureAction_UnsheatheWeapons@@UAEXXZ (Ego_r + FableWin, public virtual) on engine/CCreatureAction_UnsheatheWeapons.h and the shared CCombatActionBase.h /
//   CCreatureActionBase.h (the landed SummonerSummonInto ctor 0x008CBCF0 prelude plus `_HASPERFORMEDACTION`). No vtable is emitted (no ctor here).
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS_VIRTUAL_MODEL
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
#define FABLE_RETAIL_CCREATUREACTIONBASE_HASPERFORMEDACTION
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
#include "engine/CCreatureAction_SummonerSummonInto.h"
#include "engine/CCreatureAction_UnsheatheWeapons.h"

void CCreatureAction_UnsheatheWeapons::FinishAction()
{
    if (!HasPerformedAction())
        PerformAction();
    CCombatActionBase::FinishAction();
}
