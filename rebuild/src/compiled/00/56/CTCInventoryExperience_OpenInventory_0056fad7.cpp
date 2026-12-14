// CTCInventoryExperience::OpenInventory() -- opens the experience screen: menu bookkeeping, front-end notification, fade reset, HUD hook, sound category refresh, then snapshots the hero's experience values and opens the base inventory view
// NF515 (research HOLDS line 27, the held NF505 S1 letter respell re-landed on HP20's fixed row): OpenInventory is the public
//   virtual slot 30 of CTCInventoryExperience's vftable 0x0124F11C (hand1005), ?OpenInventory@CTCInventoryExperience@@UAEXXZ in
//   Ego_r + FableWin; the local model already has its vptr (slots 0..87), the TU emits no table, so only the self's letter changes.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail 0x0056FAD7, 278 bytes. Frame-pointer size TU: optimize("y", off) + ("s", on).
// Sound manager (agentSND2, 2026-11-10): PSoundManager is the shared engine/CASoundManager.h one; the local CSoundSystem model is gone and its slots carry the header names (RefreshCategory -> SetGainFader slot 46).
// Callees: the global open-menus counter 0x0041D122 (__fastcall, no arguments; landed as an asm bake),
// CManager::GetInstance 0x0041E5F2 and its slot 26 (+0x68) given the parent thing, the base screen hook
// 0x005BC6ED on `this` (manifest "_Dest_val<...CRegisteredMusicEntry>" is a propagated label), the main game
// component (0x013B86A0) chain +0x28 -> +0x2C and that object's slot 76 (+0x130, given false; names from
// position), std::bitset::test 0x00410DE0 + CVectorMap::LowerBound 0x0040F020 (the inline CThing::GetInterface for
// the hero experience component 0x68), the sound system (0x013B8394) slot 46 (+0xB8, SetGainFader(long, float,
// float) as named in the landed CThingSoundEmitter rows) for categories 0x10 and 0x80 with (0.0f, 500.0f), the
// tutorial sound handle map clear 0x005795C3 (+0x134; manifest "CTCCarryable::OnKill" is propagated),
// CTCHeroExperience::GetStatExperience(EHeroExperienceStatCategory) const 0x006D6510, this's slot 87 (+0x15C) given 1.
// Shape: the experience component pointer is an uninitialised out local (the miss path re-reads the key's frame
// word, as in the landed SaveExperienceValuesForCountDown 0x00570161); the map clear sits inside the sound block.
// Layout (retail; Ego_r.pdb names, the PDB's 16-byte containers are 12 in retail): TutorialSoundHandles +0x134,
// OrigGeneral..OrigWill +0x1AC..+0x1B8, AccumFadeTime +0x254; CTCHeroExperience GeneralExperience +0x14.
// HP20 (2026-11-30, R502-2 / research HOLDS 0x0056FAD7): CVectorMap.h is included before the size pragmas with the landed opt-in
//   FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26 (as 0x0057D8BE / 0x005CD4C4 / 0x00832260 do): the explicit
//   CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound instance keeps the genuine generic body in the default (speed) mode, so the
//   leaf-referenced pick-any copy at 0x0040F020 is retail's (a template instance otherwise takes the TU's size mode at its end).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF338: 0x0041D122 is the PDB public static NUISystem::CManager::OnOpenMenus() (?OnOpenMenus@CManager@NUISystem@@SIXXZ), declared below
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0056fad7 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27
// Leaf: ?OpenInventory@CTCInventoryExperience@@UAEXXZ
class CThing;
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26
#include "engine/CVectorMap.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_VIRTUALS
#define FABLE_RETAIL_STLP_MAP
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
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCINVENTORYBASE_CAPTUREBACKBUFFER
#define FABLE_RETAIL_EXPERIENCE_OPEN_PASS33
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/C3DVector.h"
#include "engine/CASoundManager.h"
#include "engine/CThing.h"
#include "engine/CTCHeroExperience.h"

void CTCInventoryExperience::OpenInventory()
{
    NUISystem::CManager::OnOpenMenus();
    NUISystem::CManager::GetInstance()->SetPlayerThing(&GetParentThing());
    CaptureBackBufferToTexture();
    AccumFadeTime = 0;
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(false);
    CTCHeroExperience* hero;
    GetParentThing().GetTC(&hero);
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10,0,500.0f);
        PSoundManager->SetGainFader(0x80,0,500.0f);
        TutorialSoundHandles.clear();
    }
    OrigGeneral = hero->GetExperiencePointsAvailableToSpend();
    OrigStrength = hero->GetStatExperience(HERO_STAT_STRENGTH);
    OrigSkill = hero->GetStatExperience(HERO_STAT_SKILL);
    OrigWill = hero->GetStatExperience(HERO_STAT_WILL);
    OpenInventoryInternalPC(true);
}
