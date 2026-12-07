// CCreatureAction_InterruptableNearAttack::Initialise() -- SetCombatAnimation("STRIKE_SHORT_FRONT") through a scoped named string, then CCombatActionBase::Initialise()
// Leaf: ?Initialise@CCreatureAction_InterruptableNearAttack@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0087C7C0, 51 bytes, thiscall. Identity: slot 12 of vftable 0x01262D94; Ego_r.pdb 0x0083FC50 + FableWin.pdb 0x02873AE0
//   ?Initialise@CCreatureAction_InterruptableNearAttack@@UAEXXZ (the landed self, unchanged; HEAD had no Leaf line).
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z 0x008574D0,
//   CCharString::~CCharString 0x0099EAE0, ?Initialise@CCombatActionBase@@UAEXXZ 0x00857520 (qualified).
// Port (agent BEH48, 2026-12-07, run uNA2; landing beh46 ruling 2): onto engine/CCreatureAction_InterruptableNearAttack.h (_VIRTUAL_MODEL). Was: a row-local
//   CCombatActionBase / class model (one placeholder slot).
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
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_VIRTUAL_MODEL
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
#include "engine/CCreatureAction_InterruptableNearAttack.h"

void CCreatureAction_InterruptableNearAttack::Initialise()
{
    {
        CCharString name("STRIKE_SHORT_FRONT", -1);
        SetCombatAnimation(name);
    }
    CCombatActionBase::Initialise();
}
