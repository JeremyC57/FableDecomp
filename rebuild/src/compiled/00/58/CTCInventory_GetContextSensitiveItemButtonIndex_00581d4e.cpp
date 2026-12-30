// CTCInventory::GetContextSensitiveItemButtonIndex(long item) const -- the slot of the item among the context-sensitive ones, -1 when it is not there
// Leaf: ?GetContextSensitiveItemButtonIndex@CTCInventory@@QBEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581D4E, 64 bytes, `ret 4`; size-optimised TU. No callees.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CTCInventory.h"
long CTCInventory::GetContextSensitiveItemButtonIndex(long item) const
{
    for (unsigned long i = 0; i < ContextSensitiveItems.size(); ++i) {
        if (ContextSensitiveItems[i] == item)
            return i;
    }
    return -1;
}
