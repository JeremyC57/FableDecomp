// Byte-exact reconstruction of 0x00581bfe
// Leaf: ?GetContextSensitivePreferredItemButtonIndex@CTCInventory@@SIJJ@Z
// GetContextSensitivePreferredItemButtonIndex(long action) -> long
// Linear search over an array of 12-byte {long key; long value; long pad}
// entries; returns value for matching key, else -1.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_CONTEXTSENSITIVEITEM
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CTCInventory.h"
#pragma optimize("s", on)
long __fastcall CTCInventory::GetContextSensitivePreferredItemButtonIndex(long thingDefIndex)
{
    std::vector<CContextSensitiveItem>::const_iterator item = ContextSensitivePreferredItems.begin();
    const std::vector<CContextSensitiveItem>::const_iterator end = ContextSensitivePreferredItems.end();
    for (; item != end; ++item) {
        if (item->ThingDefIndex == thingDefIndex)
            return item->ButtonIndex;
    }
    return -1;
}
