// Leaf: ??RCContextSensitivePriorityCompare@@QBE_NABU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@0@Z
// CContextSensitivePriorityCompare::operator()(const SEntry& left, const SEntry& right) const --
// strict-weak ordering by priority: an entry with an item uses the item's priority at +0x2c,
// otherwise the priority is looked up from the entry's id; `left` sorts first when it is higher.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005928A8, length 62 bytes.
// Callee: the __fastcall priority lookup @ 0x00581BDE (id in ecx; the manifest's
// "GetContextSensitivePreferredItemButtonIndex" label is propagated). `this` is unused.
// Shape: the left priority survives in esi across the right lookup; the bool result is formed
// through a full register (`xor ecx ; setg cl ; mov al,cl`), the plain `return a > b;` form.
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
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_CLASS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CContextSensitiveItemDef.h"
#include "engine/CContextSensitivePriorityCompare.h"
#include "engine/CTCInventory.h"
#pragma optimize("s", on)
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > CItemEntry;
static FABLE_FORCEINLINE long GetItemPriority(const CItemEntry& entry)
{
    if (!entry.second.IsNull())
        return entry.second->Priority;
    return CTCInventory::GetContextSensitivePreferredItemPriority(entry.first);
}
bool CContextSensitivePriorityCompare::operator()(const CItemEntry& left, const CItemEntry& right) const
{
    return GetItemPriority(left) > GetItemPriority(right);
}
