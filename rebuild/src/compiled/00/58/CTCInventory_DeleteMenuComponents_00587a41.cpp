// CTCInventory::DeleteMenuComponents() -- tear down the open inventory screen: cancel the key redefiner, deactivate and forget the
//   edit boxes, close the screen-specific menu (inventory: the two discarded weapon / clothing lookups; in-game menu; map; scoreboard),
//   then, if a screen was open, delete every menu component but the mouse pointer and the top-level list, keep only those two, clear
//   the manager's bastard child and action parameters and the stacked-list registry; finally no screen is open.
// Leaf: ?DeleteMenuComponents@CTCInventory@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00587A41, 338 bytes, plain `ret` (frame pointer, `leave`; the switch as a `dec eax` chain).
// Callees: NUISystem::CRedefinerList::Cancel 0x00556470, DeactivateAllEditBoxes 0x00582414, EditBoxes (+0x144) list clear 0x00592BA7,
//   ClosePCInventoryMenu 0x00584B42, ClosePCMapMenu 0x00584FE3, ClosePCScoreboard 0x00584AF6, the CThing component lookups (bitset test
//   0x00410DE0; TCI_INVENTORY_WEAPONS / _CLOTHING discarded, VC7.1 keeps only the presence tests; LowerBound 0x0040F020 out of line for
//   TCI_IN_GAME_MENU), CTCInGameMenu::CloseInGameMenuPC 0x0047DBB8, vector<CComponent*>::erase 0x00485AA7 / push_back 0x00486024,
//   NUISystem::CManager ClearBastardChild (slot 37) / ClearActionParams (slot 29), the GPreviousSelected (0x013B8A98) list clear 0x004855A3.
// Names: Ego_r.pdb + FableWin.pdb ?DeleteMenuComponents@CTCInventory@@QAEXXZ (public).
// Port (agent DEF31): was a row-local model (CThing / CVectorMap / bitset / CManager / CTCInventory stand-ins, the made-up CEditBoxList /
//   CRetailVector / CListRegistry spellings and g_ListRegistry for 0x013B8A98; leaf given unmangled); now the shared headers in the landed
//   ClosePCInventory 0x00587847 form (same opt-ins and include order). PMouse_Pointer +0x214 / PTop_Level_List +0x218 (Ego_r.pdb).
// push_back 0x00486024 (out of line, leaf-referenced) reaches vector<CComponent*>::_M_insert_overflow 0x00485DBC: the five STLport opt-ins
//   after ERASE_RANGE_OUTOFLINE (the landed 0x005ACEDA / 0x00577AC0 set: out-of-line __copy_trivial, __fastcall fill_n, the owner's /Os
//   frame-pointer overflow body) give retail's 137-byte copy and fill_n 0x0048514C (pk EQ); without them the shared header's body is a
//   140-byte NEQ copy. rebuild_abi.h first supplies FABLE_FASTCALL for the fill_n opt-in.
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
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_FILL_N_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_COMPONENT_OVERFLOW_ALLOCATE_INLINE_PASS26
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT   // RN-DEF2-1 (def7): NUISystem::CList::GPreviousSelected 0x013B8A98 is the protected static (Ego_d 1V); outside the class through FableWin's public fastcall accessor GetPreviousSelected (inline)
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_MENUCOUNT
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VOLUME
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_CLOSEPC
#define FABLE_RETAIL_CREDEFINERLIST_CANCEL
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CLOSE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26
#include "rebuild_abi.h"
#include "engine/CVectorMap.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventory.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/CWorld.h"
#include "engine/CUserProfileManager.h"
#include "engine/CASoundManager.h"
#include "engine/CTCInGameMenu.h"
#include "engine/CTCHeroOnlineScoreboard.h"
#include "engine/NUISystem_CRedefinerList.h"

// The skills screen's close (CurrentOpenMenu 1, the value OpenPCSkillsMenu 0x00587C0F stores) is empty and defined in this TU: Ego_r.pdb
// release\tc_inventory.obj holds ?ClosePCSkillsMenu@CTCInventory@@QAEXXZ as a 1-byte function (object index 19, before DeleteMenuComponents
// at 81; ClosePCStatusMenu / ClosePCOptionsMenu likewise). VC7.1 expands it in place, which leaves retail's empty `case 1` (`dec eax ; je`
// to the end of the switch); a plain `case 1: break;` is folded into the default. TLC has no address for it (no manifest or table row).
void CTCInventory::ClosePCSkillsMenu()
{
}

void CTCInventory::DeleteMenuComponents()
{
    NUISystem::CRedefinerList::Cancel();
    DeactivateAllEditBoxes(false);
    EditBoxes.clear();
    switch (CurrentOpenMenu) {
    case 1:
        ClosePCSkillsMenu();
        break;
    case 3:
        ClosePCInventoryMenu();
        {
            CTCBase* weapons;
            ParentThing->GetTC(TCI_INVENTORY_WEAPONS, &weapons);
        }
        {
            CTCBase* clothing;
            ParentThing->GetTC(TCI_INVENTORY_CLOTHING, &clothing);
        }
        break;
    case 4:
        {
            CTCInGameMenu* menu;
            if (ParentThing->GetTC(TCI_IN_GAME_MENU, &menu))
                menu->CloseInGameMenuPC(true);
        }
        break;
    case 6:
        ClosePCMapMenu();
        break;
    case 8:
        ClosePCScoreboard();
        break;
    }
    if (CurrentOpenMenu != 0) {
        for (unsigned long i = 0; i < Components.size(); ++i) {
            if (Components[i] != PMouse_Pointer && Components[i] != PTop_Level_List)
                delete Components[i];
        }
        Components.clear();
        Components.push_back(PMouse_Pointer);
        Components.push_back(PTop_Level_List);
        NUISystem::CManager::GetInstance()->ClearBastardChild();
        NUISystem::CManager::GetInstance()->ClearActionParams();
        NUISystem::CList::GetPreviousSelected().clear();
    }
    CurrentOpenMenu = (CURRENT_OPEN_MENU)0;
}
