#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CVECTORMAP_VALFIND_CONST
#define FABLE_RETAIL_CVECTORMAP_VALFIND_CARRY_SLOT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_MIXED
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
// Leaf: ?RemoveAllThingsInPrimarySlot@CTCCarrying@@QAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@_N@Z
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_CTCCARRYING_SLOTACCESS
#define FABLE_RETAIL_CTCCARRYING_REMOVEALLPRIMARY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"
#include "engine/CCarrySlotDef.h"
#include "engine/CGameDefinitionManager.h"

inline bool CTCCarrying::IsSlotPrimarySlot(long slot) const
{
    CDefPointer<const CCarrySlotDef> definition;
    CGameDefinitionManager::Get().GetDef(slot, &definition);
    return definition->PrimarySlot;
}

void CTCCarrying::RemoveAllThingsInPrimarySlot(std::vector<CThing*>& removed, bool immediately)
{
    for (CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<long, CIntelligentPointer<CThing> > >::iterator it = CarrySlots.begin(); it != CarrySlots.end(); ++it) {
        if (IsSlotPrimarySlot(it->first))
            removed.push_back(RemoveThingInCarrySlot(it->first, immediately));
    }
}

bool CTCCarrying::IsCarriedThingInPrimarySlot(const CThing& thing) const
{
    typedef CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<long, CIntelligentPointer<CThing> > > CarrySlotMap;
    CarrySlotMap::const_iterator slot = CarrySlots.ValFind(CIntelligentPointer<const CThing>(&thing));
    if (slot != CarrySlots.end() && IsSlotPrimarySlot(slot->first))
        return true;
    return false;
}