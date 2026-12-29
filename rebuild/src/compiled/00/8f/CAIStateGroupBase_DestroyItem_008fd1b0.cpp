// CAIStateGroupBase::DestroyItem(const CCharString& itemName) -- kills the creature's carried item of that definition and empties its carry slot
// Leaf: ?DestroyItem@CAIStateGroupBase@@IAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FD1B0, length 111 bytes, `ret 4`.
// Shape: the definition name is pushed before the singleton call (plain chained `Get().GetDefGlobalIndexFromName(name)`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCCARRYING_SLOTACCESS
#define FABLE_RETAIL_CTCCARRYING_CARRYSLOT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCCarrying.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

void CAIStateGroupBase::DestroyItem(const CCharString& slot_name)
{
    CTCCarrying* ptc_carrying;
    if (GetCreature().GetTC(&ptc_carrying)) {
        long slot = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(slot_name);
        CThing* item = ptc_carrying->GetThingInCarrySlot(slot);
        if (item)
            item->Kill(true);
        ptc_carrying->RemoveThingInCarrySlot(slot, false);
    }
}
