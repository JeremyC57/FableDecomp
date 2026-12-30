// CCreatureAction_FireMissileTest::PerformAction() -- makes the noise SIMPLE_NOISE and, when a shot definition is given, fires it from the weapon in the primary slot at the target
// Leaf: ?PerformAction@CCreatureAction_FireMissileTest@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D5970, 291 bytes, slot 3.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CCharString's constructor 0x0099EBF0 / destructor 0x0099EAE0, CThingCreatureBase::MakeNoise 0x00662110 and GetShotAccuracyPercentage 0x00663B10, CVectorMap::LowerBound (GetTC
//   expanded, 0x46), CTCCarrying::GetThingInPrimarySlot 0x006A1440, NThingShot::CreateShot(long, ..) 0x007C0AD0, the definition's virtual slot 1 on the last release.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSHOTACCURACYPERCENTAGE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CREATE_SHOT_PASS32
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CTCCarrying.h"
#include "engine/CMeleeCombatAbilityDef.h"
#include "engine/NThingShotHelpers.h"
#include "engine/CCreatureAction_FireMissileTest.h"

void CCreatureAction_FireMissileTest::PerformAction()
{
    if (PCreature.Get() && !PCreature->IsDead()) {
        PCreature->MakeNoise("SIMPLE_NOISE");
        if (GlobalIndex) {
            long accuracy = PCreature->GetShotAccuracyPercentage();
            CThing* weapon = 0;
            const CThingCreatureBase* creature = PCreature.Get();
            const CTCCarrying* carrying;
            if (creature->PeekTC(TCI_CARRYING, &carrying))
                weapon = carrying->GetThingInPrimarySlot();
            NThingShot::CreateShot(GlobalIndex, PCreature.Get(), weapon, PTarget.Get(), (float)accuracy, 1.0f, 1.0f, CDefPointer<const CMeleeCombatAbilityDef>(), 0, 0);
        }
    }
}
