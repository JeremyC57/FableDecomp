// Leaf: ?GetTypeFromDefIndexPC@CTCInventoryTrade@@AAE?AW4EItem_Menu_Type@1@J@Z
// CTCInventoryTrade::GetTypeFromDefIndexPC(long defIndex) -- maps an item def's inventory category to the PC trade tab: 1 weapons, 0 clothing, 2 everything else
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059C447, 617 bytes, size-optimised TU (`push 2 ; pop eax`, `leave`, `or esi,-1`).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CGameDefinitionManager::Get @ 0x0044C6B0 (static __fastcall),
// CDefinitionManager::GetDefGlobalIndexFromName(const CCharString&) @ 0x009AD410, CCharString::~CCharString @ 0x0099EAE0,
// CTCInventoryItem::GetInventoryCategory(long) @ 0x005D97B0 and GetUIInventoryCategory(long) @ 0x005D96F0 (both static __fastcall, the def index in ecx).
// Shape: twelve INVENTORY_CATEGORY_* def indices are looked up (FOOD, GIFTS, TROPHIES, POTIONS unused); each name is a named
// CCharString in its own block (a temporary would pass the ctor's eax instead of retail's re-`lea`). `this` is never read.
// The decision is one flat else-if chain with a separate `return` per value, which VC7.1 merges into retail's groups
// (`F==0 || F==1` -> push 2/pop eax; `F==2`, `F==3`, `F==4`, else -> the 2 promoted to edi). The sibling
// GetMenuBranchFromDefIndex @ 0x0059B79A has the same chain with a distinct label per case.
// Name fix (agentNF6 2026-11-10): CTCInventoryItem::GetInventoryCategory 0x005D97B0 is the static ?GetInventoryCategory@CTCInventoryItem@@SIJJ@Z (Ego_r.pdb / FableWin.pdb), was a free GetInventoryCategory.
#pragma optimize("s", on)
// Name fix (agentNF54, e196): the local CCharString / CDefinitionManager / CGameDefinitionManager / CTCInventoryItem models and the
//   free GetInventoryTabState stand-in are gone: fable_string.h, engine/CGameDefinitionManager.h and engine/CTCInventoryItem.h
//   (FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY: the static __fastcall def accessors) supply them. 0x005D96F0 is
//   ?GetUIInventoryCategory@CTCInventoryItem@@SI?AW4EUIInventoryCategory@@J@Z (Ego_r.pdb 0x0055A650 + FableWin.pdb 0x01E02250), its result
//   compared with the EUIInventoryCategory enumerators (both PDBs: TROPHIES 0 .. OTHER 4).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY
#define FABLE_RETAIL_PASS22_INVENTORY_ITEMS_ORIGINAL_ENUM
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCInventoryItem.h"

// Naming (N3 S1_SIG2): Ego_r + FableWin ?GetTypeFromDefIndexPC@CTCInventoryTrade@@AAE?AW4EItem_Menu_Type@1@J@Z (private, nested enum return).
class CTCInventoryTrade { public:
    enum EItem_Menu_Type;                               // MS forward enum, nested
private:
    EItem_Menu_Type GetTypeFromDefIndexPC(long defIndex);
};

CTCInventoryTrade::EItem_Menu_Type CTCInventoryTrade::GetTypeFromDefIndexPC(long defIndex)
{
    long melee, ranged, headwear, torso, gloves, legwear, footwear, suits;
    { CCharString name("INVENTORY_CATEGORY_FOOD", -1); CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_MELEE_WEAPONS", -1); melee = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_RANGED_WEAPONS", -1); ranged = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_HEADWEAR", -1); headwear = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_TORSO_WEAR", -1); torso = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_GLOVES", -1); gloves = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_LEGWEAR", -1); legwear = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_FOOTWEAR", -1); footwear = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_SUITS", -1); suits = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_GIFTS", -1); CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_TROPHIES", -1); CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_POTIONS", -1); CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }

    long category = CTCInventoryItem::GetInventoryCategory(defIndex);
    if (category == melee)
        return (EItem_Menu_Type)1;
    else if (category == ranged)
        return (EItem_Menu_Type)1;
    else if (category == headwear)
        return (EItem_Menu_Type)0;
    else if (category == torso)
        return (EItem_Menu_Type)0;
    else if (category == gloves)
        return (EItem_Menu_Type)0;
    else if (category == legwear)
        return (EItem_Menu_Type)0;
    else if (category == footwear)
        return (EItem_Menu_Type)0;
    else if (category == suits)
        return (EItem_Menu_Type)0;
    else if (CTCInventoryItem::GetUIInventoryCategory(defIndex) == UI_INVENTORY_CATEGORY_TROPHIES)
        return (EItem_Menu_Type)2;
    else if (CTCInventoryItem::GetUIInventoryCategory(defIndex) == UI_INVENTORY_CATEGORY_POTIONS)
        return (EItem_Menu_Type)2;
    else if (CTCInventoryItem::GetUIInventoryCategory(defIndex) == UI_INVENTORY_CATEGORY_GIFTS)
        return (EItem_Menu_Type)2;
    else if (CTCInventoryItem::GetUIInventoryCategory(defIndex) == UI_INVENTORY_CATEGORY_PRODUCE)
        return (EItem_Menu_Type)2;
    else if (CTCInventoryItem::GetUIInventoryCategory(defIndex) == UI_INVENTORY_CATEGORY_OTHER)
        return (EItem_Menu_Type)2;
    else
        return (EItem_Menu_Type)2;
}