// CTCInventoryQuests::CloseInventoryPC() -- closes the PC quest screen: unless it is the inventory screen, restores the sound groups, plays
// the exit sound, returns the hero-info manager to the previous screen, deletes every UI component, clears the front-end manager's observers /
// action params / previously selected lists / bastard child, stops the cutscene preload and closes the menus; then closes the base view,
// marks the inventory screen, clears the primitive handles and the categories, restarts 3D scene rendering and stamps the world's start frame
// Leaf: ?CloseInventoryPC@CTCInventoryQuests@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00621720, 761 bytes, plain `ret`. Speed TU (no pragmas, no frame pointer).
// Name: Ego_r.pdb 0x00599160 / FableWin.pdb 0x01F86D90 ?CloseInventoryPC@CTCInventoryQuests@@UAEXXZ (virtual: vtable 0x012585B4 slot 87 =
//   0x00621720; engine/CTCInventoryQuests.h _CLOSEINVENTORYPC, in the repo). HEAD defined the non-virtual ?CloseInventoryPC@CTCInventoryQuests@@
//   QAEXXZ on a row-local model (no table line binds either spelling: CPlayer::UninitModeNavigateInventoryQuestsScreen 0x00635560 calls slot 87).
// Port (agent DEF2, 2026-12-06, NAME_FIXES PRIORITY def6): every row-local model (CTCInventoryQuests, NInventory::CTCInventoryBase, CTCBase,
//   NUISystem::CComponent / CManager, the CComponentVector / CQuestCardVector / CNodeList / CPlayerPtr / CHudOwner / CWorldPart stand-ins,
//   CMainGameComponent, CUserProfileManager, CWorld, CPlayerGui, CTBaseSingletonNoDefaultAlloc) replaced by the shared headers.
// Members (engine/CTCInventoryQuests.h _MEMBERS + _OPENPC, engine/NInventory_CTCInventoryBase.h FABLE_RETAIL_CTCINVENTORYBASE + the
//   ALL_ITEMS_CHAIN_PASS22 typed Categories): Components +0x0C (vector<NUISystem::CComponent*>, inline clear: memmove 0x00BFEAE6), Categories
//   +0x20 (vector<NInventory::CCategory>, 0x2C bytes; cleared twice through the inline STLport erase: the counted copy loop calling
//   CCategory::operator= 0x006255B0, then __destroy_aux 0x005C2A8E), the NHeroInformationScreens::CBase subobject +0x130 (slot 3
//   IsInventoryScreen), InventoryQuestCardSelectPrimitiveHandles +0x134 (Clear 0x0041BE70 out of line, FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_
//   CLEAR_DECL_ONLY; erase(first, last) 0x00440D70 called out of line by VC7.1 here), InventoryScreen +0x14D, PreviousScreenType +0x168.
// Callees, as the landed sibling CTCInventoryMap::CloseInventory 0x005FCE60 (NF62) spells them: CUserProfileManager::Get 0x0040D2A0 + inline
//   GetSoundVolume / GetDialogueVolume, PSoundManager SetGainFader (slot 46); NUISystem::CManager::GetInstance 0x0041E5F2, GetMiscThingsDef
//   (slot 42) + PlaySoundW (slot 40) with SoundExit, ClearObservers / ClearActionParams / ClearBastardChild (slots 6 / 29 / 37), OnCloseMenus
//   0x0041D165; CIEngine slot 76 Enable3DSceneRendering / slot 56 CutscenePreload; CWorld::SetAsStarting3DRendering (inline: CTCBase::GetWorld
//   0x00686A70, CWorld::GetFrame 0x0049D870); CPlayerGui::Get -> GetPHeroInfoScreensManager 0x00437CD0 -> SelectScreenOfType 0x0066E799;
//   NInventory::CTCInventoryBase::CloseInventory 0x005BD597 (qualified; was the stand-in ?BaseCloseInventory@CTCInventoryQuests@@QAEXXZ).
// Pick-any hygiene: CCategory's copy assignment is declared (add-only opt-in FABLE_RETAIL_CCATEGORY_ASSIGN_DECL in engine/CCategory.h) and
//   __destroy_aux is declaration-only (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, 37 landed rows) and vector<CEnginePrimitiveHandle>::
//   erase(first, last) a declaration-only explicit specialization below, so the object carries no leaf-referenced copy of those three
//   out-of-line retail bodies (0x006255B0 / 0x005C2A8E / 0x00440D70). VC7.1 then writes `/alternatename:` for the referenced undefined
//   __destroy_aux<CCategory*> into .drectve, as in the landed 0x00770AC0.
// Global: NUISystem::CList::GPreviousSelected 0x013B8A98 (engine/NUISystem_CList.h FABLE_RETAIL_CLIST + _PASS22_SLIDER_PROCESS_EVENT: the protected static, RN-DEF2-1; the
//   accessor form of the landed 0x0054AC90 / 0x00559A90), its list<CList*>::clear inline here (free 0x00BFEA14 per node). Was the made-up
//   ?g_frontEndNodeList@@3UCNodeList@@A on a row-local `struct CNodeList`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CBASEOBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DECL_ONLY
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ASSIGN_DECL
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_OPENPC
#define FABLE_RETAIL_CTCINVENTORYQUESTS_CLOSEINVENTORYPC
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
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CEnginePrimitiveHandle.h"

#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryQuests.h"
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

// Declaration-only explicit specialization (RHP23-2 form, precedent 0x00770AC0): retail calls vector<CEnginePrimitiveHandle>::erase(first,
// last) 0x00440D70 out of line; the inline STLport body would add a leaf-referenced pick-any copy that differs from that row.
namespace std {
template<> vector<CEnginePrimitiveHandle, allocator<CEnginePrimitiveHandle> >::iterator
vector<CEnginePrimitiveHandle, allocator<CEnginePrimitiveHandle> >::erase(iterator first, iterator last);
}

void CTCInventoryQuests::CloseInventoryPC()
{
    if (!IsInventoryScreen()) {
        if (PSoundManager) {
            PSoundManager->SetGainFader(0x10, CUserProfileManager::Get().GetSoundVolume(), 0.0f);
            PSoundManager->SetGainFader(0x40, CUserProfileManager::Get().GetDialogueVolume(), 0.0f);
            PSoundManager->SetGainFader(0x80, CUserProfileManager::Get().GetSoundVolume(), 0.0f);
        }
        NUISystem::CManager::GetInstance()->PlaySoundW(NUISystem::CManager::GetInstance()->GetMiscThingsDef()->SoundExit, 1);
        CPlayerGui::Get().GetPHeroInfoScreensManager()->SelectScreenOfType(PreviousScreenType);
        for (unsigned long i = 0; i < Components.size(); ++i)
            delete Components[i];
        Components.clear();
        NUISystem::CManager::GetInstance()->ClearObservers();
        NUISystem::CManager::GetInstance()->ClearActionParams();
        NUISystem::CList::GetPreviousSelected().clear();
        NUISystem::CManager::GetInstance()->ClearBastardChild();
        CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().CutscenePreload(false, false);
        NUISystem::CManager::OnCloseMenus();
    }
    NInventory::CTCInventoryBase::CloseInventory();
    InventoryScreen = true;
    CEnginePrimitiveHandle* last = InventoryQuestCardSelectPrimitiveHandles.end();
    for (CEnginePrimitiveHandle* it = InventoryQuestCardSelectPrimitiveHandles.begin(); it != last; ++it)
        it->Clear();
    InventoryQuestCardSelectPrimitiveHandles.clear();
    Categories.clear();
    Categories.clear();
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(true);
    GetWorld().SetAsStarting3DRendering();
}
