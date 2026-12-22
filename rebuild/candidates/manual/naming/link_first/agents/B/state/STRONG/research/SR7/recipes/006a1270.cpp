// CTCCarrying::IsPrimarySlotFree: true when some primary carry slot exists and every primary slot is empty.
// Leaf: ?IsPrimarySlotFree@CTCCarrying@@QBE_NXZ
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_CTCCARRYING_PLAYERHIT_PASS26
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"
#include "engine/CCarrySlotDef.h"
#include "engine/CGameDefinitionManager.h"

bool CTCCarrying::IsPrimarySlotFree() const
{
    bool found = false;
    for (unsigned int i = 0; i < CarrySlots.size(); ++i) {
        CDefPointer<const CCarrySlotDef> def;
        CGameDefinitionManager::Get().GetDef(CarrySlots.begin()[i].first, &def);
        if (def->PrimarySlot) {
            if (CarrySlots.begin()[i].second.GetPItem())
                return false;
            found = true;
        }
    }
    return found;
}
