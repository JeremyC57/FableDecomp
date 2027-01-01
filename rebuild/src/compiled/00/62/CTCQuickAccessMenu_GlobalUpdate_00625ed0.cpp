// CTCQuickAccessMenu::GlobalUpdate(bool) -- tear the menu down once it is quitting, else arm Quitting when the game leaves the menu's mode
// Leaf: ?GlobalUpdate@CTCQuickAccessMenu@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00625ED0, length 569 bytes; vtable 0x01258B74 (CTCQuickAccessMenu) slot 26,
// the CTCBase GlobalUpdate(bool) slot (catalog name vfunc_26).
// Callees: CManager::GetInstance @ 0x0041E5F2 (slots +0x18, +0x74, +0x94, +0xa8, +0xa0), CRT free @ 0x00BFEA14,
// memmove @ 0x00BFEAE6, CTCBase::GetPlayerManager @ 0x00686D40, CPlayerManager::GetMainPlayer @ 0x00449970,
// CPlayer::RemoveMode @ 0x00634190, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020, the STLport
// _Rb_tree::_M_erase @ 0x00592BCE (catalog "LTextTreeWalkThrough::BuildTreeArray", propagated),
// CPlayerGui::SetSpecialAbilityButtonsAsDisplaying(bool, bool) @ 0x00437580.
// Globals: NUISystem::CList::GPreviousSelected @ 0x013B8A98 (protected static, std::list<CList*>; all three PDBs),
// the engine singleton @ 0x013B86A0, the player GUI @ 0x013B8790.
// Shape: Components.clear() as the STLport erase(begin(), end()) with a trivial pointer copy; the list clear and the two
// set clears are the inlined STLport bodies; the front-end counted result is released with the DecRef/GetRefCount pair.
// Port (C_ONE_12D): all classes are the shared ones (CTCQuickAccessMenu, CTCInventory, CTCQuestCompletionUI, CWorld, NUISystem::CManager / CList);
//   the bytes are unchanged. Calls by their own names: CManager::ClearObservers / ClearActionParams / ClearBastardChild / PlaySoundW(SoundExit),
//   CWorld::IsPerformingRegionLoad (expanded), CThing::GetTC for TCI_INVENTORY (0x11) and TCI_QUEST_COMPLETION_UI (0xfc).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_QUESTCOMPLETIONUI
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_QUICKACCESSMENU_ACTIVATE_PASS27
#define FABLE_RETAIL_INVENTORY_EXPRESSIONS_PASS26
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_MINION_INTERACTION_UPDATE_PASS29
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_GLOBALUPDATE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CTCInventory.h"
#include "engine/CTCQuickAccessMenu.h"
#include "engine/CTCQuestCompletionUI.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/NUISystem_CList.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayerGui.h"

// The tree's clear: STLport 4.6.2 _tree.h clear(), specialised here in a size-optimised region as the landed CTCQuickAccessMenu::Activate
// 0x00628000 does, so the TU's COMDAT copy is retail's /Os body at 0x00593235;
// the /O2 leaf below still expands it inline (retail 0x00625FF0 / 0x0062601F call _M_erase 0x00592BCE directly).
namespace std {
typedef pair<const long, NUISystem::CComponent*> QuickAccessComponentPair;
typedef _Rb_tree<long, QuickAccessComponentPair, _Select1st<QuickAccessComponentPair>,
                 less<long>, allocator<QuickAccessComponentPair> > QuickAccessComponentTree;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline void QuickAccessComponentTree::clear()
{
    if (_M_node_count != 0) {
        _M_erase(static_cast<_Rb_tree_node<QuickAccessComponentPair>*>(this->_M_header._M_data->_M_parent));
        this->_M_header._M_data->_M_left = this->_M_header._M_data;
        this->_M_header._M_data->_M_parent = 0;
        this->_M_header._M_data->_M_right = this->_M_header._M_data;
        _M_node_count = 0;
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}

void CTCQuickAccessMenu::GlobalUpdate(bool)
{
    if (Quitting) {
        for (unsigned long i = 0; i < Components.size(); ++i)
            delete Components[i];
        Components.clear();
        NUISystem::CManager::GetInstance()->ClearObservers();
        NUISystem::CManager::GetInstance()->ClearActionParams();
        NUISystem::CList::GetPreviousSelected().clear();
        NUISystem::CManager::GetInstance()->ClearBastardChild();
        Active = false;
        Quitting = false;
        GetPlayerManager().GetMainPlayer().RemoveMode(PLAYER_MODE_QUICK_ACCESS_MENU);
        CTCInventory* ptc_inventory = 0;
        GetParentThing().GetTC(&ptc_inventory);
        ptc_inventory->GetItemsMenuEntries().clear();
        ptc_inventory->GetAssignedIcons().clear();
        NUISystem::CManager::GetInstance()->PlaySoundW(NUISystem::CManager::GetInstance()->GetMiscThingsDef()->SoundExit, 1);
        CPlayerGui::Get().SetSpecialAbilityButtonsAsDisplaying(false, true);
        return;
    }
    if (Active) {
        if (CMainGameComponent::Get()->GetWorld().IsPerformingRegionLoad())
            Quitting = true;
        CTCQuestCompletionUI* ptc_quest_completion_ui;
        GetParentThing().GetTC(&ptc_quest_completion_ui);
        if (ptc_quest_completion_ui && ptc_quest_completion_ui->IsActive())
            Quitting = true;
    }
}

#ifdef _MSC_VER
#pragma optimize("s", on)                              // the template members that nothing calls here are size code in Fable.exe
#endif
