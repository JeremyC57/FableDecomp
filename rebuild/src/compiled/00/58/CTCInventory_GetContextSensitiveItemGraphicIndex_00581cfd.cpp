// CTCInventory::GetContextSensitiveItemGraphicIndex(long index) const -- the graphic of the context-sensitive item in the slot, 0 for an empty slot
// Leaf: ?GetContextSensitiveItemGraphicIndex@CTCInventory@@QBEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581CFD, 45 bytes, `ret 4`; size-optimised TU with a frame pointer.
// Callee: CTCInventoryItem::GetEngineGraphic(long) 0x005D96A0 (static, a CEngineGraphic by hidden result).
#pragma optimize("s", on)
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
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
#define FABLE_RETAIL_CTCINVENTORYITEM_FLAT_GETENGINEGRAPHIC
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CTCInventory.h"
#include "engine/CEngineGraphic.h"
#include "engine/CTCInventoryItem.h"
long CTCInventory::GetContextSensitiveItemGraphicIndex(long index) const
{
    if (ContextSensitiveItems[index] > 0)
        return CTCInventoryItem::GetEngineGraphic(ContextSensitiveItems[index]).BankIndex;
    return 0;
}
