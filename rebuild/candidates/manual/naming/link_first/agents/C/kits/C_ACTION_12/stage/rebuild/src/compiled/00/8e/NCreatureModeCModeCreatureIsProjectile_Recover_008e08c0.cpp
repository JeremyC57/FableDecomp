// NCreatureMode::CModeCreatureIsProjectile::Recover() -- the thrown creature lands: resume its animation and physics if it was in state 1, make it play the knockdown-recover combat action, then remove this projectile mode (0x39)
// Leaf: ?Recover@CModeCreatureIsProjectile@NCreatureMode@@AAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E08C0, 203 bytes (`ret`).
// Callees: CThingAICreature::SuspendAI(bool, long) 0x00833A10; the creature's physics object (+0x60) virtual slots 40
// (+0xa0, enable) and 44 (+0xb0, wake); CCombatAction_GenericStrikeResponseKnockdownRecoverBase(CThingCreatureBase*, bool)
// 0x00867AF0 (then the derived CCombatAction_GenericStrikeResponseKnockdownRecover vtable 0x0127191C from its inline ctor);
// Name fix (agentNF7 2026-11-10): SetCurrentAction 0x006644F0 takes const CCreatureActionBase& (Ego_r.pdb); the local CCombatActionBase stand-in (no base) replaced by the shared engine/CCombatActionBase.h, so the temporary's dtor binds ??1CCombatActionBase@@UAE@XZ 0x0062E900.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CANIMFILTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_GenericStrikeResponseKnockdownRecover.h"

namespace NCreatureMode {
class CModeCreatureIsProjectile : public CModeStandBase {   // Ego_r.pdb and FableWin.pdb; 0x88 bytes in Fable.exe
private:
    void Recover();
    C3DVector StartThrow;            // +0x68
    CAnimFilterOfGroup Filter;       // +0x74
    unsigned long OldTargetFlags;    // +0x80
    CThingCreatureBase* PCreature;   // +0x84
};

void CModeCreatureIsProjectile::Recover()
{
    CThingCreatureBase* creature = PCreature;
    if (creature->GetType() == 1) {
        static_cast<CThingAICreature*>(creature)->SuspendAI(false, 0);
        creature->GetPhysicsTC()->EnableNavigator(true);
        creature->GetPhysicsTC()->ReturnToDefaultInteractionFlags();
    }
    PCreature->SetCurrentAction(CCombatAction_GenericStrikeResponseKnockdownRecover(*PCreature, false));
    CTCCreatureModeManager* modes;
    PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
    modes->RemoveMode(0x39);
}
}
