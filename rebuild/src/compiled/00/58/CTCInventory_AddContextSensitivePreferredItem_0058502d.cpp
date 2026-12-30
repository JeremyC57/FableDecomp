// CTCInventory::AddContextSensitivePreferredItem(const CCharString&, long, long) -- registers a thing def (by name) the hero carries as a context-sensitive preferred item, once
// Leaf: ?AddContextSensitivePreferredItem@CTCInventory@@QAE_NABVCCharString@@JJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0058502D, 114 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`), `ret 0Ch`.
// Callees: CTCBase::GetDefinitionManager() @ 0x006869D0, CDefinitionManager::GetDefGlobalIndexFromName(const
//          CCharString&) @ 0x009AD410, NInventory::CTCInventoryBase::GetNumberOfItemsOfTypeInInventory(long)
//          @ 0x005BDF08, std::vector<CContextSensitiveItem>::push_back(const CContextSensitiveItem&) @ 0x00594782
//          (manifest "Vector_PushBack_Uint") on the static list @ 0x013B8B40.
// Shape: the name argument is pushed before the manager getter (arguments first); a def that is unknown (`<= 0`)
// or not carried returns false; the static list is walked with its begin/end in eax/edx (12-byte records) and an
// existing positive entry for the same def returns false; the new record is a named local built in the frame
// (ThingDefIndex [ebp-0Ch], ButtonIndex, Priority).
// Layout: PDB CTCInventory::CContextSensitiveItem {ThingDefIndex, ButtonIndex, Priority} (12 bytes).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // NF349: GetDef<CThingBaseDef> pick-any copy = size-mode owner 0x0042AF3C (scaffolding, not retail)
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_CONTEXTSENSITIVEITEM
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_CLASS
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CRGBColour.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CContextSensitiveItemDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CTCInventory.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
inline CTCInventory::CContextSensitiveItem::CContextSensitiveItem(long thing_def_index, long button_index, long priority)
    : ThingDefIndex(thing_def_index), ButtonIndex(button_index), Priority(priority)
{
}
bool CTCInventory::AddContextSensitivePreferredItem(const CCharString& defName, long button, long priority)
{
    long defIndex = GetDefinitionManager().GetDefGlobalIndexFromName(defName);
    if (defIndex > 0 && GetNumberOfItemsOfTypeInInventory(defIndex) > 0) {
        for (std::vector<CContextSensitiveItem>::iterator it = ContextSensitivePreferredItems.begin(); it != ContextSensitivePreferredItems.end(); ++it) {
            if (it->ThingDefIndex > 0 && it->ThingDefIndex == defIndex)
                return false;
        }
        ContextSensitivePreferredItems.push_back(CContextSensitiveItem(defIndex, button, priority));
        return true;
    }
    return false;
}
