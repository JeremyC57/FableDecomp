// CTCCarriedActionUseGiveBeer::OnActionUse(CThing& thing) -- an idle creature uses carried beer: it gives it to a targeted thing that can be drunk (talkable, in range), whose drunkenness rises by ten seconds of drinking; without such a target it drinks the beer itself
// Leaf: ?OnActionUse@CTCCarriedActionUseGiveBeer@@UAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007ED2C0, 350 bytes, `ret 4` (vtable slot 28).
// Callees: CThingCreatureBase::IsPerformingAnyAction 0x006622A0, CTCActionUseBase::OnActionUse 0x007EAB90, CVectorMap::LowerBound const 0x004365B0 (TCI_TARGETING) and
//   0x0040F020 (TCI_DRUNKENNESS), CTCTargetingBase::IsTargetedThingOfType 0x007F5A70 and slots 38 IsTargetedThingInRange / 33 GetPTargetedThing,
//   CCreatureAction_GiveItemToThing's constructor 0x0062D9E0 and destructor 0x00628EE0, CCreatureAction_Drink's constructor 0x00843510, CThingCreatureBase::SetCurrentAction
//   0x006644F0, ~CBaseIntelligentPointer 0x00A01C10, ~CCreatureActionBase 0x00693EF0. Data: CTCDrunkenness::DrunkennessDeltaPerSecondOfDrinking 0x0126DEAC, 10.0f 0x01237F0C.
// Classes: all from the shared headers, with the switches of the landed row 0x0062A7F0.
// Shape: the actions are temporaries passed straight to SetCurrentAction (the give action's destructor is called, the drink action's is expanded); the target is asked for again
//   before each use; the drink is a named local read before the pushes.
#define FABLE_RETAIL_GREETING_PASS23
#define FABLE_RETAIL_GOTOPUB_DRINK_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CTCTARGETINGBASE_OFTYPE
#define FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#define FABLE_RETAIL_CCREATUREACTION_GIVEITEMTOTHING_CTOR
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_DRINK_CONSTRUCTORS
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/ETargetingType.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCDrunkenness.h"
#include "engine/CCreatureAction_GiveItemToThing.h"
#include "engine/CCreatureAction_Drink.h"
#include "engine/CTCCarriedActionUseGiveBeer.h"

void CTCCarriedActionUseGiveBeer::OnActionUse(CThing& thing)
{
    CThingCreatureBase* user = static_cast<CThingCreatureBase*>(&thing);
    if (user->IsPerformingAnyAction())
        return;
    CTCActionUseBase::OnActionUse(thing);
    const CTCTargetingBase* targeting;
    if (user->PeekTC(TCI_TARGETING, &targeting)) {
        if (targeting->IsTargetedThingOfType(TARGETING_TALKABLE) && targeting->IsTargetedThingInRange(2)) {
            if (!targeting->GetPTargetedThing()->HasTC(TCI_DRUNKENNESS))
                return;
            CThing* item = ParentThing;
            user->SetCurrentAction(CCreatureAction_GiveItemToThing(*user, *targeting->GetPTargetedThing(), *item));
            CTCDrunkenness* drinker = 0;
            targeting->GetPTargetedThing()->GetTC(TCI_DRUNKENNESS, &drinker);
            drinker->DrankSecs(10.0f);
            return;
        }
    }
    CThing* drink = ParentThing;
    user->SetCurrentAction(CCreatureAction_Drink(*user, *drink));
}
