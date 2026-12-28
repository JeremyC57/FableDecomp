// CTCInventoryTrade::AddWantedItemToList(long itemDefIndex, NUISystem::CList* list, NUISystem::CViewport* viewport) -- console wanted-items screen: builds a menu entry for one wanted item, wires its five actions (add the item model on select, remove it on unselect, load the wanted-item description into the viewport on select, unload it on unselect, load the entry's name when it becomes visible) and adds the entry to the list
// Leaf: ?AddWantedItemToList@CTCInventoryTrade@@QAEXJPAVCList@NUISystem@@PAVCViewport@3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059CB90, 953 bytes, thiscall `ret 0Ch`. Frame-pointer size TU: optimize("y",off) + ("s",on).
// Identity: Ego_r.pdb / FableWin.pdb ?AddWantedItemToList@CTCInventoryTrade@@QAEXJPAVCList@NUISystem@@PAVCViewport@3@@Z (the PDB scope is
//   CTCInventoryTrade, not NInventory); the console twin of the landed AddWantedItemToListPC 0x0059D270, ported from it: the console
//   menu-entry template, the console item-model target, no frame parameter, and the entry added with AddScrollingChildAndSetOffsets
//   (CList slot +0x260, 0x0059CF04) instead of the PC form's dynamic add (+0x264).
// DEF50 (R48-3 category B): the CActionParam inline-dtor opt-ins, so this TU's pick-any ??_GCActionParam* copies expand the
// inline dtor as retail's 0x0041C88F / 0x0041C8C5 / 0x0047CE87 / 0x0047CEBD do. Row code unchanged.
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY_SON_TU   // DEF50: was ..._YOFF_TU (NF364); this TU now keeps y at the command line outside the row function
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_WANTEDLIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#define FABLE_RETAIL_CMENUENTRY_UNSELECTED_VISIBLE
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CCLICKABLE_SHARED_ACTION
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26   // 0x0053FD00 as in Fable.exe
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryTrade.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CMenuEntry.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamString.h"
using namespace NUISystem;

// DEF50 (R48-3 category B): optimize("y", off) is scoped to this function (it was file-wide), so the TU's pick-any copies
// (the CActionParam ??_G, list<CActionParam*> insert / _M_create_node, ...) build frame-pointer-omitted as retail's.
void CTCInventoryTrade::AddWantedItemToList(long itemDefIndex, CList* list, CViewport* viewport)
{
    CManager* manager = CManager::GetInstance();
    CCountedPointer<CComponent> entry;
    CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
    entry.Reset(manager->CreateMenuEntryComponent(L"INVALID NAME", 0.0f, 1.0f, "UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW",
                                                  0.0f, "", 0.0f, "PC_BUTTON_BASTARD"));
    CMenuEntry* menuEntry = static_cast<CMenuEntry*>(entry.Get());
    CCountedPointer<CAction> addModel(new CAction);
    addModel->ActionType = UI_ACTION_ADD_MESH_CHILD;
    addModel->UIActionParams.push_back(new CActionParamSLONG(itemDefIndex));
    addModel->AddParam(entry.Get(), addModel);
    CWideString model(L"UI_ITEM_MODEL_TEMPLATE_NEW");
    addModel->UIActionParams.push_back(new CActionParamString(model));
    entry->AddActionOnSelected(addModel);
    CCountedPointer<CAction> removeModel(new CAction);
    removeModel->ActionType = UI_ACTION_REMOVE_MESH_CHILD;
    removeModel->AddParam(entry.Get(), removeModel);
    menuEntry->AddActionOnUnselected(removeModel);
    CCountedPointer<CAction> loadDesc(new CAction);
    loadDesc->ActionType = UI_ACTION_LOAD_WANTED_ITEM_DESC;
    loadDesc->UIActionParams.push_back(new CActionParamSLONG(itemDefIndex));
    loadDesc->AddParam(viewport, loadDesc);
    loadDesc->AddParam(entry.Get(), loadDesc);
    entry->AddActionOnSelected(loadDesc);
    CCountedPointer<CAction> unloadDesc(new CAction);
    unloadDesc->ActionType = UI_ACTION_UNLOAD_WANTED_ITEM_DESC;
    unloadDesc->AddParam(entry.Get(), unloadDesc);
    menuEntry->AddActionOnUnselected(unloadDesc);
    CCountedPointer<CAction> loadName(new CAction);
    loadName->ActionType = UI_ACTION_LOAD_ITEM_MENU_ENTRY_NAME;
    loadName->UIActionParams.push_back(new CActionParamSLONG(itemDefIndex));
    loadName->AddParam(entry.Get(), loadName);
    loadName->UIActionParams.push_back(new CActionParamSLONG(1));
    menuEntry->AddActionOnVisible(loadName);
    list->AddScrollingChildAndSetOffsets(entry);
}
#pragma optimize("y", on)
