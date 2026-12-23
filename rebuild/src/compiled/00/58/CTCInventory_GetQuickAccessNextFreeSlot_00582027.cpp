// Leaf: ?GetQuickAccessNextFreeSlot@CTCInventory@@QBEJJ@Z
// Option S unit for CTCInventory: owner 0x00582027 GetQuickAccessNextFreeSlot, thin row 0x0058509F OnItemAdded (one class, one object). Retail
// does not reload ecx after the call: VC7.1 knows the callee leaves it alone only when the callee is compiled earlier in the same TU.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCInventory.h"
#pragma optimize("s", on)

long CTCInventory::GetQuickAccessNextFreeSlot(long item) const
{
    long result = -1;
    for (unsigned long i = 0; i < QuickAccessItems.size(); ++i) {
        if (QuickAccessItems.begin()[i] == 0) {
            result = i;
            break;
        }
        if (QuickAccessItems.begin()[i] > 0 && QuickAccessItems.begin()[i] == item)
            break;
    }
    return result;
}
#pragma optimize("y", off)
void CTCInventory::OnItemAdded(long item, bool assign_quick_access, bool silent)
{
    NInventory::CTCInventoryBase::OnItemAdded(item, assign_quick_access, silent);
    if (assign_quick_access) {
        long slot = GetQuickAccessNextFreeSlot(item);
        if (slot != -1)
            SetThingAsQuickAccessItem(item, slot, false);
    }
    ContextSensitiveUpdate = true;
}
