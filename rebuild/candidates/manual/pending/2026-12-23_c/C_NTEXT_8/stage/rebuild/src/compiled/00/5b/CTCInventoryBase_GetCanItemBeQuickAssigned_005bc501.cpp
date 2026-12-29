// NInventory::CTCInventoryBase::GetCanItemBeQuickAssigned() -- whether the selected item can be put on a quick-access slot (bool, +0x34)
// Leaf: ?GetCanItemBeQuickAssigned@CTCInventoryBase@NInventory@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC501, `mov al,[ecx+34h] ; ret`.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#include "fable_string.h"
#include "engine/CDefPointer.h"
namespace NUISystem { class CComponent; class CList; }
#include "engine/NInventory_CTCInventoryBase.h"

bool NInventory::CTCInventoryBase::GetCanItemBeQuickAssigned()
{
    return CanItemBeQuickAssigned;
}
