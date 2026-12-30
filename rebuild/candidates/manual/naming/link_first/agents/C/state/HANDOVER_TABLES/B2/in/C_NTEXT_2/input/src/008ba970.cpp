// CCreatureAction_CastWillHarvestSoulSpell::PerformAction() -- kills the living target and gives its soul to the caster's special abilities
// Leaf: ?PerformAction@CCreatureAction_CastWillHarvestSoulSpell@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008BA970.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::Kill 0x004C9B80, the LowerBound of the interface map 0x0040F020 (GetTC is expanded),
//   CTCSpecialAbilities::AddHarvestedSoul 0x0072A840.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_ADDHARVESTEDSOUL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ThingAlive.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastWillHarvestSoulSpell.h"
#include "engine/CTCSpecialAbilities.h"

void CCreatureAction_CastWillHarvestSoulSpell::PerformAction()
{
    if (IS_THING_ALIVE(PTarget)) {
        PTarget->Kill(true);
        CTCSpecialAbilities* tc_special_abilities;
        PCreature->GetTC(TCI_SPECIAL_ABILITIES, &tc_special_abilities);
        tc_special_abilities->AddHarvestedSoul();
    }
}
