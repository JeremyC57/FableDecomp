// CAIStateGroup_UsesSeat::GetUpFromSeat() -- free the seat's action point and perform the get-up action (bench or seat animation); when it does not complete, drop the sitting movement mode and report failure
// Leaf: ?GetUpFromSeat@CAIStateGroup_UsesSeat@@IAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00938A10, length 363 bytes, plain `ret`. Ego_r.pdb name (protected, bool).
// Callees: CCharString() 0x0099E4B0 / operator=(const CCharString&) 0x0099EFB0 / ~CCharString 0x0099EAE0,
//   CBaseIntelligentPointer::GetPItem 0x00A01B50 (PSeat +0x14), CVectorMap::LowerBound 0x0040F020 (inlined GetInterface 0x2D =
//   CTCUserActionPointBase, bit 13 of +0x24, and 0x31 = CTCCreatureModeManager, bit 17; unchecked: a miss reads the key
//   slot), CTCUserActionPointBase::SetActionPointAsFree 0x007FEF40 (pushes the index onto FreeActionPointIndexes +0xC), CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&)
//   0x00858030 / SetCombatAnimation 0x008574D0 / ~CCombatActionBase 0x0062E900 (CCreatureAction_GetUpFromSitting's
//   inline ctor and dtor, vtable 0x01276C2C), CAIStateGroupBase::AIAction_PerformActionAndWait 0x0097DB70,
//   CTCCreatureModeManager::RemoveMode 0x0073ABA0.
// Data: the get-up animation names GET_UP_FROM_CHAIR_ANIM_NAME @ 0x013BB6E0 ("ST_STAND_UP_FROM_SEAT") and GET_UP_FROM_BENCH_ANIM_NAME @ 0x013BB6E8
//   ("ST_STAND_UP_FROM_BENCH") -- descriptive names of the landed sibling OnReplace 0x009387F0.
// Layout: Ego_r.pdb CAIStateGroup_UsesSeat (PSeat +0x14, GotSeatPos +0x1C, Sitting +0x1D, SeatPosIndex +0x20,
//   SittingOnBench +0x30; no engine header carries the methods); CCreatureAction_GetUpFromSitting SittingMode +0x114 /
//   RemoveOnPerformAction +0x118 (PDB +0x12C / +0x130 over the PDB's 0x18-larger CCombatActionBase).
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013BB6E8 GET_UP_FROM_BENCH_ANIM_NAME (anonymous namespace; initializer 0x01221B00), was g_GetUpNameAlternate.
//   0x013BB6E0 GET_UP_FROM_CHAIR_ANIM_NAME (anonymous namespace; initializer 0x01221AC0), was g_GetUpName.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table 0x01276C2C has retail's 81 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_CTOR_INLINE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_GetUpFromSitting.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingObject.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CAIStateGroup_UsesSeat.h"
namespace { extern CCharString GET_UP_FROM_CHAIR_ANIM_NAME; }                // 0x013BB6E0 (descriptive)
namespace { extern CCharString GET_UP_FROM_BENCH_ANIM_NAME; }                // 0x013BB6E8 (descriptive)

bool CAIStateGroup_UsesSeat::GetUpFromSeat()
{
    CCharString animation;
    long sitting_mode;
    if (SittingOnBench) {
        animation = GET_UP_FROM_BENCH_ANIM_NAME;
        sitting_mode = 9;
    } else {
        animation = GET_UP_FROM_CHAIR_ANIM_NAME;
        sitting_mode = 8;
    }
    Sitting = false;
    CTCUserActionPointBase* action_point;
    PSeat.Get()->GetTC(TCI_SINGLE_USER_ACTION_POINTS, &action_point);
    action_point->SetActionPointAsFree(SeatPosIndex);
    GotSeatPos = false;
    SeatPosIndex = -1;
    if (AIAction_PerformActionAndWait(CCreatureAction_GetUpFromSitting(GetCreature(), animation, sitting_mode, false), false) != 2) {
        CTCCreatureModeManager* modes;
        GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
        modes->RemoveMode(sitting_mode);
        return false;
    }
    return true;
}