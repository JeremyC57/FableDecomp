// CTCInventoryMap::OpenInventory() -- opens the world-map screen: remembers the previous hero-info screen, opens the base inventory, fades the sound channels, builds the map menu and the mouse pointer and keeps both components
// Inline-budget: /d2inlS12 -- only the size-optimised scaffolding COMDATs see it (the row body is /O2): it expands
//   allocator::allocate -> malloc in the _M_insert_overflow copy as the owner 0x00485DBC does (smallest N, the 0x005414A0 sweep).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 27 (family acc, DECISIONS_W26 D5): the callee FindTeleports 0x005FC620 is private in both PDBs (AAE).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006116E0, 535 bytes (+ int3 padding), speed TU (no frame pointer, `sub esp,10h`).
// Sound manager (agentSND2, 2026-11-10): PSoundManager is the shared engine/CASoundManager.h one; the local CSoundSystem model is gone and its slots carry the header names (FadeChannel -> SetGainFader slot 46).
// Callees: NHeroInformationScreens::CBase slots 2 (+0x08) / 3 (+0x0C) through the +0x130 secondary base,
//   NInventory::CTCInventoryBase 0x005BC6ED (manifest "_Dest_val<...>" is propagated; named descriptively) and OpenInventory 0x005BD4EA,
//   CManager::GetInstance 0x0041E5F2 + manager slots 16 (+0x40) / 26 (+0x68) + CreateComponent 0x0041DB1D,
//   CPlayerGui::GetPHeroInfoScreensManager 0x00437CD0 ((&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) 0x013B8790), CManager::GetCurrentScreen 0x0066E7BD /
//   SelectScreenOfType 0x0066E799, the sound system's slot 46 (+0xB8) (g 0x013B8394), OnOpenMenus 0x0041D122, the input
//   controller's slot 76 (+0x130), FindTeleports 0x005FC620, the map-menu builder 0x0060EEB0 (manifest
//   "CTCInventoryMap_BuildMapMenu"), component slots 43 (+0xAC) / 48 (+0xC0), this's slots 32 (+0x80) / 46 (+0xB8),
//   vector _M_insert_overflow 0x00485DBC (same-TU stand-in body, as the landed CTCCreditsUI::Activate 0x007E4B60).
// Shape: the player-GUI global is read into a named local before the screen-type call; the failed-build arm (CloseInventory)
//   is the else of `if (screen)` so VC7.1 places it after the push_back tail as retail does.
// NF213 (2026-11-21, q6333 / q6342): the header-less CRetailVector stand-in (its same-TU explicit instantiation bound 0x00485DBC as
//   ?_M_insert_overflow@?$CRetailVector@PAVCComponent@NUISystem@@@@QAE...K_N@Z) is the STLport vector<NUISystem::CComponent*> of
//   stlport/fable_containers.h (Ego_r.pdb NInventory::NInventory::CTCInventoryBase +0x0C Components). push_back's growth call binds the
//   protected IAE ?_M_insert_overflow@?$vector@PAVCComponent@NUISystem@@V?$allocator@... (the 0x00485DBC self leaf). The body
//   stays visible and out of line (OVERFLOW_OUTOFLINE, as the HEAD same-TU body); its pick-any copy is the owner's through
//   FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY with COPY_TRIVIAL_OUTOFLINE + FILL_N_FASTCALL, and push_back's
//   through FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NUISYSTEM_CCOMPONENT_SIZE_BODY (Fidelity: scaffolding, not retail; owners 0x00485DBC /
//   0x00486024). The other local models (CCharString, NUISystem::CComponent / CManager, ...) are HEAD debt, unchanged.
// NF214 (2026-11-21, q6333 / q6342, NF213 option d): the overflow body's callee fill_n<NUISystem::CComponent**> is visible and out of
//   line through FABLE_RETAIL_STLP_FILL_N_NUISYSTEM_CCOMPONENT_SIZE_BODY (optimize("s", on), as its owner row 0x0048514C sets): with it
//   declared only, the caller lost retail's register allocation (DIFFER 546v535). Its pick-any copy grades MATCH against 0x0048514C
//   (23 bytes); the overflow copy equals the owner 0x00485DBC (137 = 137, bytes and relocations, both naming the same fill_n symbol).
// NF217 (2026-11-21, q12372 / q12373): the local NHeroInformationScreens::CBase / CManager models and the local CCharString are gone:
//   the row uses the shared engine/NHeroInformationScreens_CManager.h (+ _CBase.h) and fable_string.h. 0x0066E799 now binds the PDB
//   ?SelectScreenOfType@CManager@NHeroInformationScreens@@QAEXW4EScreenType@2@@Z (was the stand-in SetCurrentScreenType(long)) and
//   0x0066E7BD the const-return ?GetCurrentScreen@CManager@NHeroInformationScreens@@QAEPBVCBase@2@XZ (was QAEPAV), both PDBs (Ego_r.pdb
//   0x006A0C9B / 0x006A0CAB, FableWin.pdb 0x02115ADC / 0x0211514F) and the reloc_bindings witness 0x00577216. The secondary base's slot 3
//   is the header's IsInventoryScreen (was the stand-in IsActive; 0x00577216 calls it there), PreviousScreenType is EScreenType (Ego_r.pdb).
// WN1B (wfn1, 2026-12-01; one-binder closure): the map-menu callee 0x0060EEB0 is CTCInventoryMap::ConstructPCMapList(bool, bool*)
//   (Ego_r.pdb / FableWin.pdb ?ConstructPCMapList@CTCInventoryMap@@QAEPAVCComponent@NUISystem@@_NPA_N@Z, the target's self; the
//   declaration engine/CTCInventoryMap.h carries and the landed 0x00589A30 binds), respelled in the row-local model (NF544-1); the
//   two `push 0` are (false, 0). Was ?BuildMapMenu@CTCInventoryMap@@QAEPAVCComponent@NUISystem@@JJ@Z.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF338: 0x0041D122 is the PDB public static NUISystem::CManager::OnOpenMenus() (?OnOpenMenus@CManager@NUISystem@@SIXXZ), declared in the model above
//   Layout: retail CTCInventoryMap (landed OnCreate 0x00602E30 / DrawPreparePrimitivesForRendering 0x005FAF50): the
//   NHeroInformationScreens::CBase secondary base +0x130, AccumFadeTime +0x140, the teleports-found flag +0x234,
//   PreviousScreenType +0x244.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006116e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_EXPANDED_RANGE
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_COMPONENT_OVERFLOW_ALLOCATE_INLINE_PASS26
#define FABLE_RETAIL_STLP_FILL_N_NUISYSTEM_CCOMPONENT_SIZE_BODY
// Leaf: ?OpenInventory@CTCInventoryMap@@UAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_CAPTUREBACKBUFFER
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_MENUCOUNT
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCINVENTORYMAP_OPEN_PASS33
#define FABLE_RETAIL_CTCINVENTORYMAP_FINDTELEPORTS
#define FABLE_RETAIL_CTCINVENTORYMAP_PCMAPLIST
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryMap.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/C3DVector.h"
#include "engine/CASoundManager.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"

void CTCInventoryMap::OpenInventory()
{
    PreviousScreenType = NHeroInformationScreens::NULL_SCREEN_TYPE;
    if (!IsInventoryScreen()) {
        CaptureBackBufferToTexture();
        AccumFadeTime = 0.0f;
        NUISystem::CManager::GetInstance()->SetPlayerThing(&GetParentThing());
        PreviousScreenType = CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetPHeroInfoScreensManager()->GetCurrentScreen()->GetScreenType();
        SetInventorySelectionState(INVENTORY_SELECTION_STATE_CATEGORIES);
        WorldMapActive = true;
        FindTeleports();
    }
    if (!IsInventoryScreen()) {
        CPlayerGui& gui = CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get();
        gui.GetPHeroInfoScreensManager()->SelectScreenOfType(GetScreenType());
    }
    NInventory::CTCInventoryBase::OpenInventory();
    NUISystem::CManager::GetInstance()->SetMapInventory(this);
    if (IsInventoryScreen())
        return;
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10, 0, 500.0f);
        PSoundManager->SetGainFader(0x40, 0, 500.0f);
        PSoundManager->SetGainFader(0x80, 0, 500.0f);
    }
    NUISystem::CManager::OnOpenMenus();
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(false);
    NUISystem::CComponent* screen = ConstructPCMapList(false, 0);
    if (screen) {
        NUISystem::CComponent* pointer = NUISystem::CManager::GetInstance()->CreateComponent("UI_MOUSE_POINTER", false);
        pointer->Initialise();
        Components.push_back(pointer);
        screen->Initialise();
        screen->ChangeState(5UL);
        Components.push_back(screen);
    } else {
        AddCloseInventoryEvent();
    }
}
