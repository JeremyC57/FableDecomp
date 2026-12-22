// CCreatureAction_ScorpionChargeInto::Initialise() -- animation CHARGE_INTO, base Initialise; turn a live target's 0x93
// Leaf: ?Initialise@CCreatureAction_ScorpionChargeInto@@UAEXXZ
// component toward the scorpion; then create the charge obstruction one willpower-indicator radius (+0.2) ahead of the
// scorpion and keep it in PObstruction
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Layout: retail CCombatActionBase is 0x114 (Ego_r.pdb +0x18), so ChargeDistance +0x114 and PObstruction +0x118 (PDB
//   +0x12c/+0x130); PTarget +0xa8; CThing def pointer +0x70, interface bitset +0x20, map +0x44, physics +0x60.
// Shape: GetSubDef<CAICreatureWillPowerIndicatorDef> (0x008C5A50) sits in this TU, so it has a same-TU noinline stand-in
//   (the def pointer's address does not escape: VC keeps it in edi and the release has no null test); operator* is the
//   constructor form with the scale on the left, operator+ the constructor form (Z, Y, X computed, then stored).
// B_SH_UNIT_00657BA0 (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; 0x008C5A50 GetSubDef<CScorpionKingBattleDef> is called by its own name.
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICALSHIELDSPELL_ALLOWREACTIONS
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_CREATE
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGEINTO
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGEINTO_INITIALISE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/ThingAlive.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPhysicalShieldSpell.h"
#include "engine/CTCDPhysicalObstruction.h"
#include "engine/CScorpionKingBattleDef.h"
#include "engine/CCreatureAction_ScorpionChargeInto.h"

void CCreatureAction_ScorpionChargeInto::Initialise()
{
    SetCombatAnimation("CHARGE_INTO");
    CCombatActionBase::Initialise();
    CTCPhysicalShieldSpell* shield;
    if (IS_THING_ALIVE(PTarget) && PTarget->GetTC(TCI_PHYSICAL_SHIELD_SPELL, &shield))
        shield->AllowReactionsOnHitFromAttacker(&*PCreature, true);
    CDefPointer<const CScorpionKingBattleDef> def;
    PCreature->PeekBaseDef().GetSubDef(&def);
    C3DVector offset = PCreature->GetPhysicsTC()->GetFacingVector() * (def->ClawObstructionRadius + 0.2f);
    CThing* obstruction = CTCDPhysicalObstruction::Create(PCreature->GetPos() + offset, PCreature->GetPos() + offset, def->ClawObstructionRadius);
    if (obstruction)
        PObstruction = CIntelligentPointer<CThing>(obstruction);
}
