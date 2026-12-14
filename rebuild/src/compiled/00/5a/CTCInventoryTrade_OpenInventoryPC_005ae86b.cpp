// CTCInventoryTrade::OpenInventoryPC() -- open the PC trade screen: base screen preparation, HUD off, fade reset, the three sound categories refreshed, front-end notifications, the top-level list built, the mouse pointer component created and registered, then the base inventory opened and the screen marked open
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005AE86B, length 263 bytes, plain `ret`. Frame-pointer size TU: optimize("y",off)
// Sound manager (agentSND2, 2026-11-10): PSoundManager is the shared engine/CASoundManager.h one; the local CSoundSystem model is gone and its slots carry the header names (RefreshCategory -> SetGainFader slot 46).
// + ("s",on). Vtable 0x0125318C slot (rtti abs reference); FableWin.pdb ?OpenInventoryPC@CTCInventoryTrade@@UAEXXZ.
// Callees: CTCInventoryBase::CaptureBackBufferToTexture @ 0x005BC6ED, the main game component (0x013B86A0) chain +0x28 -> +0x2C slot 76
// (+0x130, SetEnabled(false)), the sound system (0x013B8394) slot 46 (+0xB8, SetGainFader(long, float, float)) for
// categories 0x10 / 0x40 / 0x80 with (0.0f, 500.0f @ 0x01237584), NUISystem::CManager::GetInstance @ 0x0041E5F2 and
// its slots 23 (+0x5C, given this; name descriptive) and 26 (+0x68, OnThingInventoryOpened(ParentThing)), CTCInventoryTrade
// @ 0x005ACEDA (no arguments: builds the PC screen; name descriptive), CCharString @ 0x0099EBF0 / ~ @ 0x0099EAE0
// ("UI_MOUSE_POINTER" @ 0x0124DFB4), CManager::CreateComponent(const CCharString&, bool) @ 0x0041DB1D, the pointer's slot 43
// (+0xAC, a reset hook), the base Components vector's push_back(const T&) @ 0x00486024, CTCInventoryBase::OpenInventory @
// 0x005BD4EA.
// Shape: the landed CTCInventoryExperience::OpenInventory (0x0056FAD7) model: the front-end manager fetched once into a local
// (edi) after the sound block, the pointer's name a block-scoped CCharString (the member address kept in ebx for the store,
// the reset call and the push_back).
// Layout: retail CTCInventoryTrade (see ~CTCInventoryTrade 0x0059EC48): Components +0x0c (base), InventoryTradeOpen +0x218,
// PMouse_Pointer +0x21c, AccumFadeTime +0x228.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x005BD4EA ?OpenInventory@CTCInventoryBase@NInventory@@UAEXXZ (was ?OpenInventory@CTCInventoryTrade@@QAEXXZ)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005ae86b (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?OpenInventoryPC@CTCInventoryTrade@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYBASE_CAPTUREBACKBUFFER
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENINVENTORYPC
#define FABLE_RETAIL_CTCINVENTORYTRADE_ACTUALINVENTORYPC
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#include "engine/CTCInventoryTrade.h"
#include "engine/CASoundManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"

#pragma optimize("y", off)
#pragma optimize("s", on)
void CTCInventoryTrade::OpenInventoryPC()
{
    CaptureBackBufferToTexture();
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(false);
    AccumFadeTime = 0.0f;
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10, 0.0f, 500.0f);
        PSoundManager->SetGainFader(0x40, 0.0f, 500.0f);
        PSoundManager->SetGainFader(0x80, 0.0f, 500.0f);
    }
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    manager->SetInventoryTrade(this);
    manager->SetPlayerThing(&GetParentThing());
    ConstructActualInventoryPC();
    {
        CCharString name("UI_MOUSE_POINTER");
        PMouse_Pointer = manager->CreateComponent(name, false);
    }
    PMouse_Pointer->Initialise();
    Components.push_back(PMouse_Pointer);
    NInventory::CTCInventoryBase::OpenInventory();
    InventoryTradeOpen = true;
}
