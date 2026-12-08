// CTCInventoryTrade::CloseInventory() -- closes the console trade screen: returns the hero-info manager to the previous screen type, resets the trade lists, closes the base view, deletes every UI component, clears the buy / sell maps, clears the UI manager's observers, action params, previous-selection stack and bastard child, restarts 3D scene rendering, restores the sound groups, plays the exit sound, checks the weapons screen for sold wielded weapons and closes the menus
// NFB3 trade (acctB_b12a4, 2026-12-08): 0x0059D9AD is ?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ (Ego_r.pdb 0x0060C1A9, 21 bytes in
//   tc_inventory_trade.obj + FableWin.pdb 0x02314855); `ResetTradeLists` is in no PDB set. Declared through engine/CTCInventoryTrade.h's existing
//   opt-in FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29 (as 0x005ACEDA).
// Leaf: ?CloseInventory@CTCInventoryTrade@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059F304, 538 bytes, plain `ret`. Frame-pointer size TU: optimize("y",off) + ("s",on).
//   Identity: Ego_r.pdb / FableWin.pdb ?CloseInventory@CTCInventoryTrade@@UAEXXZ; CTCInventoryTrade vtable 0x01253034 slot 31 (+0x7C) = 0x0059F304.
// NF62 (2026-11-17, round 7): whole-row port onto the shared headers (the local CTCInventoryTrade / NInventory::CTCInventoryBase / CTCBase /
//   CThing / NUISystem::CManager / CPlayerGui / CUserProfileManager / CMainGameComponent / CWorld models and the CComponentVector /
//   CComponentPairMap / node-list / player-pointer stand-ins are gone). Callees, retail -> shared spelling:
//   CPlayerGui::Get (PClass 0x013B8790) -> GetPHeroInfoScreensManager 0x00437CD0 -> NHeroInformationScreens::CManager::SelectScreenOfType
//   0x0066E799 (PreviousScreenType +0x174); ResetInventoryTradeItems 0x0059D9AD; NInventory::CTCInventoryBase::CloseInventory 0x005BD597 (qualified;
//   was the stand-in BaseCloseInventory); vector<CComponent*>::erase 0x00485AA7; ItemsToBuy / ItemsToSell tree clear 0x005B1C18;
//   NUISystem::CManager slots 6 ClearObservers / 29 ClearActionParams / 37 ClearBastardChild around the
//   NUISystem::CList::GPreviousSelected (0x013B8A98) clear 0x004855A3; CIEngine slot 76 Enable3DSceneRendering / slot 56 CutscenePreload;
//   CWorld::SetAsStarting3DRendering (inline: CTCBase::GetWorld 0x00686A70, CWorld::GetFrame 0x0049D870); CUserProfileManager::Get
//   0x0040D2A0 + inline GetSoundVolume / GetDialogueVolume; PSoundManager SetGainFader (slot 46); GetMiscThingsDef (slot 42) +
//   PlaySoundW (slot 40) with SoundExit +0x1A8; CThing::GetTC (0x00410DE0 / 0x0040F020) and CTCInventoryWeapons::CheckForSoldWieldedWeapons
//   0x005CB780; NUISystem::CManager::OnCloseMenus 0x0041D165.
// Header: overlay opt-in FABLE_RETAIL_CTCINVENTORYTRADE_CLOSEINVENTORY (the two virtual declarations).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_CLOSEINVENTORY
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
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
#define FABLE_RETAIL_CWORLD_QUESTCOMPLETIONUI
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VOLUME
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
// LowerBound 0x0040F020 (60 bytes) is the /O2 copy: FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26 defines the
//   CVectorMap<ETCInterfaceType, CTCBase*> instance, included before the size pragmas (the landed 0x005ACEDA form; def7 pk hygiene).
#define FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26
#include "engine/CVectorMap.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#define FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29   // NFB3: ?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ (0x0059D9AD)
#include "engine/CTCInventoryTrade.h"
#include "engine/CTCInventoryWeapons.h"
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
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"

void CTCInventoryTrade::CloseInventory()
{
    CPlayerGui::Get().GetPHeroInfoScreensManager()->SelectScreenOfType(PreviousScreenType);
    ResetInventoryTradeItems();
    NInventory::CTCInventoryBase::CloseInventory();
    for (unsigned long i = 0; i < Components.size(); ++i)
        delete Components[i];
    Components.clear();
    ItemsToBuy.clear();
    ItemsToSell.clear();
    NUISystem::CManager::GetInstance()->ClearObservers();
    NUISystem::CManager::GetInstance()->ClearActionParams();
    NUISystem::CList::GetPreviousSelected().clear();
    NUISystem::CManager::GetInstance()->ClearBastardChild();
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(true);
    GetWorld().SetAsStarting3DRendering();
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10, CUserProfileManager::Get().GetSoundVolume(), 0.0f);
        PSoundManager->SetGainFader(0x40, CUserProfileManager::Get().GetDialogueVolume(), 0.0f);
        PSoundManager->SetGainFader(0x80, CUserProfileManager::Get().GetSoundVolume(), 0.0f);
    }
    NUISystem::CManager::GetInstance()->PlaySoundW(NUISystem::CManager::GetInstance()->GetMiscThingsDef()->SoundExit, 1);
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().CutscenePreload(false, false);
    CTCInventoryWeapons* weapons;
    if (ParentThing->GetTC(TCI_INVENTORY_WEAPONS, &weapons))
        weapons->CheckForSoldWieldedWeapons();
    NUISystem::CManager::OnCloseMenus();
}
