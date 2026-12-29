// CAIStateGroup_RangedCombatUsePreferredFirePoint::OnReplace() -- give the claimed fire point free and forget it; then take a live creature out of its combat manager when it is in melee as an attacker, and end the ranged-combat mode (0x19)
// Leaf: ?OnReplace@CAIStateGroup_RangedCombatUsePreferredFirePoint@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095D3A0, length 285 bytes.
// Callees: CBaseIntelligentPointer constructor 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / destructor 0x00A01C10 (table 0x01238C6C), CVectorMap::LowerBound 0x0040F020
//   (the expanded GetTC), CTCSinglePersonOccupiable::SetOccupier 0x0087C390, CThingCreatureBase::IsInMeleeAsAttacker 0x00662410 / GetCombatManager 0x00661ED0,
//   CCombatManager::DeregisterCombatant 0x006ED9C0, CTCCreatureModeManager::RemoveMode 0x0073ABA0.
// Shape: the look-up of the fire point's component is not tested: when it fails, SetOccupier is called through the never-written local, as in retail. The call is
//   written in both arms; VC7.1 joins them with the component already in ecx (one call after a joined pointer is 2 bytes longer).
#define FABLE_RETAIL_CAISTATEGROUP_RANGEDCOMBATUSEPREFERREDFIREPOINT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_RANGEDCOMBATUSEPREFERREDFIREPOINT_IMPLICIT_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATMANAGER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/CTCSinglePersonOccupiable.h"
#include "engine/CCombatManager.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAIStateGroup_RangedCombatUsePreferredFirePoint.h"

void CAIStateGroup_RangedCombatUsePreferredFirePoint::OnReplace()
{
    if (IS_THING_ALIVE(PFirePoint)) {
        CTCSinglePersonOccupiable* point;
        CThing* thing = PFirePoint.Get();
        if (thing->HasTC(TCI_SINGLE_PERSON_OCCUPIABLE))
            ((CTCSinglePersonOccupiable*)&thing->GetTC(TCI_SINGLE_PERSON_OCCUPIABLE))->SetOccupier(0);
        else
            point->SetOccupier(0);
        PFirePoint = CIntelligentPointer<CThing>(0);
    }
    CThingCreatureBase* creature = &GetCreature();
    if (creature && !creature->IsDead()) {
        if (GetCreature().IsInMeleeAsAttacker())
            GetCreature().GetCombatManager().DeregisterCombatant(GetCreature());
        CTCCreatureModeManager* modes;
        if (GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &modes))
            modes->RemoveMode(0x19);
    }
}
