// CCreatureAction_TrollWhackGroundBase::Initialise() -- the virtual InitAnimation() (slot 81), then CCombatActionBase::Initialise() (a tail jump)
// Leaf: ?Initialise@CCreatureAction_TrollWhackGroundBase@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C5FD0, 19 bytes, thiscall. Identity: slot 12 of the CCreatureAction_TrollWhackGroundBase vftable 0x0128E0EC
//   (and of the derived TrollTunnel 0x0128E504, which does not override it).
// Name: Ego_r.pdb 0x008FD720 + FableWin.pdb 0x02A27ED0 ?Initialise@CCreatureAction_TrollWhackGroundBase@@UAEXXZ (public virtual).
// Callees: InitAnimation through the vtable (call [eax+0x144], slot 81 ?InitAnimation@CCreatureAction_TrollWhackGroundBase@@MAEXXZ),
//   ?Initialise@CCombatActionBase@@UAEXXZ 0x00857520 (qualified, tail jump).
// Port + respell (agent BEH48, 2026-12-07, run uAC2): was ?Initialise@Fable_TrollInit_008c5fd0@@QAEXXZ, a made-up struct over 81 placeholder slots
//   (in no PDB set); now the member on engine/CCreatureAction_TrollWhackGroundBase.h (FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CLASS, wf8).
//   The out-of-line TrollTunnel ctor 0x00908160 (this run) emits the base and derived vtables, whose slot 12 is this function (vtgate2).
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
#include "engine/CCreatureAction_TrollWhackGroundBase.h"

void CCreatureAction_TrollWhackGroundBase::Initialise()
{
    InitAnimation();
    CCombatActionBase::Initialise();
}
