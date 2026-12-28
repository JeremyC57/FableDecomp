// CTCInventoryAbilities::GetMiscThingsDef() const -- looks up the "UI_MISC_THINGS_DEF" definition and returns a counted pointer to it
// Leaf: ?GetMiscThingsDef@CTCInventoryAbilities@@ABE?BV?$CDefPointer@$$CBVCUIMiscThingsDef@NUISystem@@@@XZ
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb (private).
// Retail 0x005EE3B3, 101 bytes, `ret 4` (hidden result pointer; `this` in ecx is not used).
// Evidence: called with ecx = the component and a frame result slot from CTCInventoryAbilities code (0x005EEEB5, 0x005F1B69, ...).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CGameDefinitionManager::Get 0x0044C6B0,
//   CDefinitionManager::GetGlobalIndexFromClassIndex 0x009AD390, CDefinitionManager::GetDef<NUISystem::CUIMiscThingsDef> 0x0042B312
//   (called at 0x005EE3F3).
// Shape: the class name is a temporary of the index statement; the frame word it leaves is used again by the definition handle.
#if defined(_MSC_VER)
#pragma optimize("s", on)
#pragma optimize("y", off)
#endif
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_EXPRESSIONS
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCInventoryAbilities.h"

const CDefPointer<const NUISystem::CUIMiscThingsDef> CTCInventoryAbilities::GetMiscThingsDef() const
{
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CDefPointer<const NUISystem::CUIMiscThingsDef> def;
    CGameDefinitionManager::Get().GetDef(index, &def);
    return def;
}
