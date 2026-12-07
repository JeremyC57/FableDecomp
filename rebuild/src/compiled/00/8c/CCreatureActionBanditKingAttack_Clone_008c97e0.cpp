// CCreatureAction_BanditKingAttack::Clone() const -- `return new CCreatureAction_BanditKingAttack(*this);` with the implicit copy constructor inlined
//   (CCombatActionBase copy constructor 0x0062F3B0, this class's vftable store, the two flag bytes)
// Leaf: ?Clone@CCreatureAction_BanditKingAttack@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C97E0, 71 bytes: operator new(0x118) 0x00BFEA1A, null test, ??0CCombatActionBase@@QAE@ABV0@@Z 0x0062F3B0,
//   vftable 0x01281B0C store, FaceTarget / ForceCauseRecoil byte copies (+0x114 / +0x115); vftable slot 11.
// Port + respell (agent BEH41, uBK): was ?Clone@CCreatureAction_BanditKingAttack@@QAEPAUCBase_0062f3b0@@XZ on a generated `CBase_0062f3b0` stand-in
//   base (one of 12 bodies of this shape); now the PDB member (Ego_r + FableWin ?Clone@CCreatureAction_BanditKingAttack@@UBEPAVCCreatureActionBase@@XZ,
//   public const virtual; header VIRTUAL_MODEL slot 11) on the shared headers, the base copy ctor by its PDB spelling (MELEE_COPYCTOR). The prelude
//   is the uBK ctor 0x008C9410's text verbatim, so this object's ??_7 / ??_G pick-any copies equal the ctor's (81 slots as retail 0x01281B0C).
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
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_NATURAL_TAIL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_CTOR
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
#include "engine/CCreatureAction_BanditKingAttack.h"

CCreatureActionBase* CCreatureAction_BanditKingAttack::Clone() const
{
    return new CCreatureAction_BanditKingAttack(*this);
}
