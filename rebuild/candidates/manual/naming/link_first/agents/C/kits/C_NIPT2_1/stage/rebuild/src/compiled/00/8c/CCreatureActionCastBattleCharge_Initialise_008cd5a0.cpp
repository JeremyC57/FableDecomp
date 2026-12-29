// CCreatureAction_CastBattleCharge::Initialise() -- names the cast animation, runs the base Initialise, adds a CTCBattleCharge component to the owner and aims it at the action's target; an override sets the dash distance and turns the owner along the stored direction, an AI-state owner gets the cast level, and a live target thing is handed over
// Leaf: ?Initialise@CCreatureAction_CastBattleCharge@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CD5A0, 393 bytes.
// Callees: CCreatureActionBase::SetCombatAnimation 0x008574D0 ("..." literal 0x01283E30), CCombatActionBase::Initialise
//          0x00857520, CThing::AddTC 0x004C9D60 (literal 0x0123C4C0), the component's SetPTarget(CThing*, bool) 0x007A7150,
//          physics vtable slot 74 SetFacingAnglesFromRHSet (the landed CastAssassinRush::Initialise 0x008CD470 model),
//          CBaseIntelligentPointer ctor/GetPItem/SetPItem/dtor 0x00A01B10/B50/B90/C10 (CIntelligentPointer<CThing> vtable 0x01238C6C).
// The item is handed over with SetPItemRemoved(CIntelligentPointer<CThing>), by value (FableWin.pdb; expanded in retail): that is the copy of the pointer in the bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCREATUREACTION_CASTBATTLECHARGE_PROTOTYPE
#define FABLE_RETAIL_CCREATUREACTION_CASTBATTLECHARGE_CONSTRUCTORS
#define FABLE_RETAIL_VT_CCREATUREACTION_CASTBATTLECHARGE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CTCBATTLECHARGE_STARTUP_PASS24
#define FABLE_RETAIL_CTCBATTLECHARGE_CREATEHIT_PASS27
#define FABLE_RETAIL_BATTLE_CHARGE_RUSH_PASS29
#define FABLE_RETAIL_CTCBATTLECHARGE_SETPTARGET
#define FABLE_RETAIL_CTCBATTLECHARGE_CAST_SETTERS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_CastBattleCharge.h"
#include "engine/CTCBattleCharge.h"
#include "engine/ThingAlive.h"

void CCreatureAction_CastBattleCharge::Initialise()
{
    SetCombatAnimation("ST_BATTLE_CHARGE_CAST");
    CCombatActionBase::Initialise();
    CTCBattleCharge* ptc_battle_charge = GFDebugPDynamicCast(PCreature->AddTC("CTCBattleCharge", true, 0), (CTCBattleCharge*)0);
    ptc_battle_charge->SetPTarget(PTarget.Get(), IsZTargetting);
    if (Override) {
        ptc_battle_charge->SetDistanceToDash(Distance);
        CTCPhysicsBase& physics = *PCreature->GetPhysicsTC();
        CRightHandedSet orientation(C3DVector(0.0f, 0.0f, 1.0f), Dir);
        physics.SetFacingAnglesFromRHSet(orientation);
    }
    if (PCreature->GetType() == 1)
        ptc_battle_charge->SetAICasting(Level);
    CIntelligentPointer<CThing> item_removed = PItemRemoved;
    if (IS_THING_ALIVE(item_removed))
        ptc_battle_charge->SetPItemRemoved(item_removed);
}
