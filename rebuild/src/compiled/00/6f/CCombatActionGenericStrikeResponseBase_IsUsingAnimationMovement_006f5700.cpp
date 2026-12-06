// CCombatAction_GenericStrikeResponseBase::IsUsingAnimationMovement() const -- true only when MoveOnHitOverride (+0x134) is set, and then
//   whatever the base CCombatActionBase::IsUsingAnimationMovement answers (tail call); false otherwise
// Leaf: ?IsUsingAnimationMovement@CCombatAction_GenericStrikeResponseBase@@MBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F5700, 18 bytes, thiscall: mov al,[ecx+134h] ; test al,al ; je ; jmp 0x008562F0 ; xor al,al ; ret.
// Name (agent DEF10, 2026-12-06, run gsr; T3 nf324 0x006F5700 port): Ego_r.pdb (0x0071BC70) + FableWin.pdb (0x023F2050) name sets, the
//   RTTI-placed vftable slot (as the HEAD Stand-in line said). Was the free stand-in
//   ?CCombatAction_GenericStrikeResponseBase_IsUsingAnimationMovement@@YIDPAUGS@@@Z over a row-local `struct GS` whose `virtual_tgt` member
//   gave 0x008562F0 a second name (?virtual_tgt@GS@@QAEDXZ, table line witness 0x006F5700); the callee is the landed
//   ?IsUsingAnimationMovement@CCombatActionBase@@MBE_NXZ (Ego_r + FableWin, run cab6), called qualified, so the table line goes.
// Port (R522-7): the shared engine/CCombatAction_GenericStrikeResponseBase.h over engine/CCombatActionBase.h in its retail MELEE layout (the
//   define set of the landed callee 0x008562F0, run cab6) with the add-only declaration opt-in FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_ISUSINGANIMATIONMOVEMENT;
//   MoveOnHitOverride is the header's member at +0x134 ("native setters at 134/135").
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_ISUSINGANIMATIONMOVEMENT
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_GenericStrikeResponseBase.h"

bool CCombatAction_GenericStrikeResponseBase::IsUsingAnimationMovement() const
{
    if (MoveOnHitOverride)
        return CCombatActionBase::IsUsingAnimationMovement();
    return false;
}
