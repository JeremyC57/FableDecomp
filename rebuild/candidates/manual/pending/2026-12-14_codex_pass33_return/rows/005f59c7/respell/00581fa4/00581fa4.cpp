// Both Ego_r and FableWin identify this as the const quick-access member.
// Leaf: ?GetQuickAccessItemGraphicIndex@CTCInventory@@QBEJJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CTCINVENTORYITEM_FLAT_GETENGINEGRAPHIC
#include "engine/ETCInterfaceType.h"
#include "engine/CEngineGraphic.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInventoryItem.h"
#pragma optimize("y",off)
#pragma optimize("s",on)
long CTCInventory::GetQuickAccessItemGraphicIndex(long index) const
{
    if (*(QuickAccessItems.begin() + index) > 0)
        return CTCInventoryItem::GetEngineGraphic(*(QuickAccessItems.begin() + index)).BankIndex;
    return 0;
}
