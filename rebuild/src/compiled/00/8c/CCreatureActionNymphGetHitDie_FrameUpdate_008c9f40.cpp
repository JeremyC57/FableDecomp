// CCreatureAction_NymphGetHitDie::FrameUpdate() -- base FrameUpdate, then lower the nymph towards the ground: Z = ground height below it + HeightOnInit * (1 - progress)
// Leaf: ?FrameUpdate@CCreatureAction_NymphGetHitDie@@UAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C9F40, length 125 bytes (+ int3 padding).
// Callees: CCombatActionBase::FrameUpdate @ 0x00859D80 (direct base call, first), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8,
// twice), CThing::GetPos @ 0x004C73D0 (const C3DVector&), the action's progress getter @ 0x006925E0 (float; manifest label
// "CInputTypeMouseMovementEvent::operator==" is propagated), CCreatureActionBase::GetWorldMap @ 0x00692C10,
// CWorldMap::GetHeightZBelowPos(const C3DVector*) @ 0x0063E480, the physics component's virtual slot 30 (`call [edx+78h]` on thing+0x60).
// Shape: the position is copied by value (three integer moves into the frame), `1.0f - progress` is `fsubr [1.0f]`, the height
// offset `HeightOnInit * (...)` is a named float local parked in the frame word below the vector, the new Z is the ground height plus
// that offset; the physics component comes through an inline accessor (straight into ecx). HeightOnInit is the engine header's
// member (PDB +0x160, retail +0x148: CCombatActionBase is 0x114 bytes in retail).
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00692C10 ?GetWorldMap@CCreatureActionBase@@IAEAAVCWorldMap@@XZ (was ?GetWorldMap@CCombatActionBase@@QAEPAVCWorldMap@@XZ)
// Port + respell (agent BEH52, 2026-12-07, run uNG; landing beh50 NAME_FIXES lead): the row-local CTCPhysicsBase / CWorldMap / CCombatActionBase /
//   CCreatureAction_NymphGetHitDie / CCreatureActionBase models replaced by the shared headers on the sibling FinishAction row 0x008C9FC0's prelude
//   (engine/CCreatureAction_NymphGetHitDie.h PROTOTYPE + new add-only _FRAMEUPDATE). Self: the public non-virtual
//   ?FrameUpdate@CCreatureAction_NymphGetHitDie@@QAEXXZ -> the PDB public virtual ?FrameUpdate@CCreatureAction_NymphGetHitDie@@UAEXXZ (Ego_r 0x009015D0 +
//   FableWin 0x02A2EF00; retail vftable 0x012640CC slot 56 = 0x008C9F40). Callees by their PDB spellings: 0x006925E0
//   ?GetPercentageComplete@CCreatureActionBase@@QBEMXZ (Ego_r 0x00518F30 + FableWin 0x01DB9290; was the made-up ?GetProgress@CCombatActionBase@@QAEMXZ,
//   whose only emitter this row was), 0x00692C10 ?GetWorldMap@CCreatureActionBase@@IAEAAVCWorldMap@@XZ (Ego_r + FableWin; header _DAMAGE_ACTION_PASS29),
//   0x0063E480 ?GetHeightZBelowPos@CWorldMap@@QBEMABVC3DVector@@@Z (CWorldMap.h _HEIGHTZ); the physics slot-30 call is CTCPhysicsBase::SetPosition
//   (engine/CTCPhysicsBase.h slot 30 after CTCBase's 28 and GetOffsetVector / GetOffsetVector3D; was the made-up SetPositionOnGround, a virtual call,
//   so no symbol). Bytes unchanged.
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
#define FABLE_RETAIL_CCREATUREACTIONBASE_PEEKTHINGSEARCHTOOLS
#define FABLE_RETAIL_DAMAGE_ACTION_PASS29
#define FABLE_RETAIL_DRAGON_SWOOP_PASS29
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
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_DEFAULTCTOR   // the prototype header's inline default ctor names it (declaration only)
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_TYPED
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_FINISHACTION
#define FABLE_RETAIL_CCREATUREACTION_NYMPHGETHITDIE_PROTOTYPE
#define FABLE_RETAIL_CCREATUREACTION_NYMPHGETHITDIE_FRAMEUPDATE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_HEIGHTZ
class CThingSearchTools;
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
#include "engine/CWorldMap.h"
#include "engine/CCombatAction_GenericStrikeResponseBase.h"
#include "engine/CCreatureAction_NymphGetHitDie.h"

void CCreatureAction_NymphGetHitDie::FrameUpdate()
{
    CCombatActionBase::FrameUpdate();
    C3DVector position = PCreature.Get()->GetPos();
    float height = HeightOnInit * (1.0f - GetPercentageComplete());
    position.Z = GetWorldMap().GetHeightZBelowPos(position) + height;
    PCreature.Get()->GetPhysicsTC()->SetPosition(position);
}
