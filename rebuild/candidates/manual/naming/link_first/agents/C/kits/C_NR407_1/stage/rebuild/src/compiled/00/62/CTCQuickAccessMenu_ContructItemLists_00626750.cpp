// CTCQuickAccessMenu::ContructItemLists(std::vector<std::pair<long,long> >& items, NUISystem::CList* list, NUISystem::CComponent* owner, CCountedPointer<NUISystem::CComponent>& actions_list) -- the quick-access expressions list: for every (def index, count) pair a branch menu entry with the expression-text template registered in the inventory's ItemsMenuEntries, the assigned quick-access icon (left / right / up / down, recorded in AssignedIcons), a LOAD_ITEM_MENU_ENTRY_NAME action (def index, entry, 1) and a LOAD_QUICK_MENU_EXPRESSIONS_ICON action (def index, entry) shown when visible, the def index as the entry's thing parameter, the entry added to the list and the shared actions list as its child
// Leaf: ?ContructItemLists@CTCQuickAccessMenu@@AAEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCList@NUISystem@@PAVCComponent@5@AAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// Inline-budget: inline_depth(0) -- the constructor 0x00429C15 of the RIGHT, UP and DOWN icons: Fable.exe calls it there and expands it for the LEFT one; the size body
//   would be expanded everywhere (with the destructor below: 1,902 for 1,771 bytes). (Before: the flag /d2inlT59, not needed any more.)
// Inline-budget: inline_depth(0) -- the closing brace of the DOWN icon: Fable.exe calls the destructor 0x00429C53 there and expands it for the other three.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00626750, 1771 bytes, thiscall `ret 10h` at 0x00626E38 (then int3 padding to 0x00626E40), speed TU
//   (`sub esp,60h`, no frame pointer).
// Identity (two sources): Ego_r.pdb 0x0066B1E0 / FableWin.pdb 0x0211B330 ?ContructItemLists@CTCQuickAccessMenu@@AAEXAAV?$vector@U?$pair@JJ@
//   std@@...@Z (private; the vector overload); its only caller 0x0062764C is CTCQuickAccessMenu::ConstructExpressionCategoryList-labelled
//   0x00627400 (the expressions category); same body family as the map overload 0x00626110 and the landed
//   CTCInventoryAbilities::ContructItemLists 0x005F077F (vector<pair<long,long> > of expression items).
// Callees: NUISystem::CManager::GetInstance 0x0041E5F2 / CreateMenuEntryComponent 0x00428494 / CreateComponent 0x0041DB1D;
//   CThing::GetTC<CTCInventory> (inline: the interface bitset bit 17 at +0x20, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
//   0x0040F020); map<long, CComponent*>::operator[] 0x005949C3 (CTCInventory::ItemsMenuEntries +0x1FC / AssignedIcons +0x208);
//   CCountedPointer<CComponent> (T*) 0x00429C15 (expanded at the LEFT site) / Reset 0x00429C6F / ~ 0x00429C53 (the DOWN icon) and the
//   expanded release; CCountedPointer<CAction> expanded (deleter 0x00429F43), CAction() expanded (malloc 0x00BFEA0E for the two
//   STLport list heads), CActionParamSLONG expanded (vtable 0x012366F4), list<CActionParam*>::push_back expanded,
//   CAction::AddParam(CActionParam*, CCountedPointer<CAction>&) 0x0053FDE0, operator new 0x00BFEA1A / delete 0x00BFE9BC;
//   CWideString(const unsigned short*) 0x0099B6B0 / ~ 0x0099B510, CCharString(const char*, long) 0x0099EBF0 / ~ 0x0099EAE0;
//   CComponent slot 59 AddChild (+0xEC), CMenuEntry slots 150 AddThingActionParam (+0x258) / 153 AddActionOnVisible (+0x264),
//   CList slot 152 AddScrollingChildAndSetOffsets (+0x260).
// Shape (chunk 2013): shared headers only (engine/CTCInventory.h QUICKACCESS members, CMenuEntry ACTIONLISTS, CActionParamSLONG); the
//   hdr/ overlay opt-in FABLE_RETAIL_CACTION_INLINE_CTOR makes the CAction constructor visible so the speed TU expands it as retail.
//   `CTCInventory* inventory = 0; ParentThing->GetTC(&inventory);` before the loop (FABLE_RETAIL_CTHING_GETTC_EXPANDED: the slot
//   stays 0 when the bit is clear).
//   `for (unsigned long i = 0; i < items.size(); ++i)` (`jbe` / `jb`), items[i].first re-read at each use, the entry built by
//   the (T*) constructor expanded.
#define FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER
#define FABLE_RETAIL_CACTIONPARAMSLONG_SIZE_OWNER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_COMPONENT_COUNTED_POINTER_OWNERS_PASS32
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_ACTION_LIST_OWNERS_PASS33
#define FABLE_RETAIL_STLP_ALLOC_PROXY_REBIND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_USEBUTTONACTION
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_CCLICKABLE_SHARED_ACTION
#define FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#define FABLE_RETAIL_CMENUENTRY_ACTIONLISTS
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27   // DEF52: the class's inline dtor (both PDBs: user-declared public virtual); this TU's ??_G copy expands it
#define FABLE_RETAIL_CACTION_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
// Fidelity: scaffolding, not retail (NF347 measurement, NF350 run dir; T3 nf340 0x005949C3): FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY keeps
//   map::operator[] declaration-only, so this TU no longer emits its map<long,NUISystem::CComponent*>::operator[] copy (NEQ to retail
//   0x005949C3: retail's is size-compiled, 69 bytes, this /O2 copy 115); the leaf is unchanged and calls the external symbol, which the
//   landed owner row 0x005949C3 defines under the same four-argument STLport spelling.
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CACTION_DTOR_SIZE_BODY
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_action_params_list.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInventoryItem.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CMenuEntry.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_EActionType.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/CTCQuickAccessMenu.h"

void CTCQuickAccessMenu::ContructItemLists(std::vector<std::pair<long, long> >& items, NUISystem::CList* list, NUISystem::CComponent* owner,
                                           CCountedPointer<NUISystem::CComponent>& actions_list)
{
    using namespace NUISystem;
    CManager* manager = CManager::GetInstance();
    CTCInventory* inventory = 0;
    ParentThing->GetTC(&inventory);
    for (unsigned long i = 0; i < items.size(); ++i) {
        CCountedPointer<CComponent> entry(manager->CreateMenuEntryComponent(L"INVALID NAME", 0.0f, 1.0f, "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_FOR_QUICK_ACCESS",
                                                                            0.0f, "UI_QUICK_ACCESS_EXPRESSION_MENU_ENTRY_TEXT", 0.0f, "PC_BUTTON_BASTARD"));
        inventory->ItemsMenuEntries[items[i].first] = entry.Get();
        if (inventory->QuickAccessItems[2] == items[i].first) {
            CCountedPointer<CComponent> icon(manager->CreateComponent("UI_ASSIGNED_LEFT_ITEM_ICON", false));
            entry->AddChild(icon);
            inventory->AssignedIcons[2] = icon.Get();
        } else if (inventory->QuickAccessItems[3] == items[i].first) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            CCountedPointer<CComponent> icon(manager->CreateComponent("UI_ASSIGNED_RIGHT_ITEM_ICON", false));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            entry->AddChild(icon);
            inventory->AssignedIcons[3] = icon.Get();
        } else if (inventory->QuickAccessItems[0] == items[i].first) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            CCountedPointer<CComponent> icon(manager->CreateComponent("UI_ASSIGNED_UP_ITEM_ICON", false));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            entry->AddChild(icon);
            inventory->AssignedIcons[0] = icon.Get();
        } else if (inventory->QuickAccessItems[1] == items[i].first) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            CCountedPointer<CComponent> icon(manager->CreateComponent("UI_ASSIGNED_DOWN_ITEM_ICON", false));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            entry->AddChild(icon);
            inventory->AssignedIcons[1] = icon.Get();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        CMenuEntry* menu_entry = static_cast<CMenuEntry*>(entry.Get());
        CCountedPointer<CAction> load_name(new CAction);
        load_name->ActionType = UI_ACTION_LOAD_ITEM_MENU_ENTRY_NAME;
        load_name->UIActionParams.push_back(new CActionParamSLONG(items[i].first));
        load_name->AddParam(entry.Get(), load_name);
        load_name->UIActionParams.push_back(new CActionParamSLONG(1));
        menu_entry->AddActionOnVisible(load_name);
        CCountedPointer<CAction> load_icon(new CAction);
        load_icon->ActionType = UI_ACTION_LOAD_QUICK_MENU_EXPRESSIONS_ICON;
        load_icon->UIActionParams.push_back(new CActionParamSLONG(items[i].first));
        load_icon->AddParam(entry.Get(), load_icon);
        menu_entry->AddActionOnVisible(load_icon);
        menu_entry->AddThingActionParam(items[i].first);
        list->AddScrollingChildAndSetOffsets(entry);
        entry->AddChild(actions_list);
    }
}
