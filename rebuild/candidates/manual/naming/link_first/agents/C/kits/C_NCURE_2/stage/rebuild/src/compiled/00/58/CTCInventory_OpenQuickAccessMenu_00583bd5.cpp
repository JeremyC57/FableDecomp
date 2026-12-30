// Leaf: ?OpenQuickAccessMenu@CTCInventory@@QAEXXZ
// CTCInventory::OpenQuickAccessMenu() -- opens the owner's quick-access inventory menu unless the in-game menu or the quest start screen is up, the GUI is busy or a hero information screen is showing, and only when the menu is neither active nor closing
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() called (0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail 0x00583BD5, 255 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: std::bitset::test 0x00410DE0 + the const CVectorMap::LowerBound 0x004365B0 (two const inline GetInterface
// lookups: the in-game menu component 0xC6 and the quest start component 0xFC) and the non-const LowerBound 0x0040F020
// (the inventory menu component 0xF6), CPlayerGui::GetPHeroInfoScreensManager() const 0x00437CD0 (global 0x013B8790),
// CTCQuickAccessMenu::IsActive() const 0x00625930 / IsQuitting() const 0x00625940 and Activate() 0x00628000 (Ego_r.pdb +
// FableWin.pdb; engine/CTCQuickAccessMenu.h, interface type 0xF6 = TCI_QUICK_ACCESS_MENU).
// Shape: each blocker is `PeekTC(...) && component && component->flag (+0xC)`; the type constant
// lives in edi and the lookup key in the one frame word; every blocker returns early.
// Layout: CTCInGameMenu::InGameMenuOpen +0x0C (engine header); CTCQuestCompletionUI::Active +0x0C;
// CSubtitleRenderer::InCutscene inside CPlayerGui (+0xF6), NHeroInformationScreens::CManager's open flag +0x34 (engine headers).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_CTCQUICKACCESSMENU_ISACTIVE
#define FABLE_RETAIL_CTCQUICKACCESSMENU_ISQUITTING_ACTIVATE
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_INCUTSCENE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_ISOPEN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#pragma optimize("s", on)
#include "engine/CTCInventory.h"
#include "engine/CPlayerGui.h"
#include "engine/CSubtitleRenderer.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CTCInGameMenu.h"
#include "engine/CTCQuestCompletionUI.h"
#include "engine/CTCQuickAccessMenu.h"

void CTCInventory::OpenQuickAccessMenu()
{
    const CTCInGameMenu* in_game_menu;
    if (ParentThing->PeekTC(TCI_IN_GAME_MENU, &in_game_menu) && in_game_menu && in_game_menu->IsOpen())
        return;
    const CTCQuestCompletionUI* quest_ui;
    if (ParentThing->PeekTC(TCI_QUEST_COMPLETION_UI, &quest_ui) && quest_ui && quest_ui->IsActive())
        return;
    if (CPlayerGui::Get().GetSubtitleRenderer().IsInCutscene())
        return;
    if (CPlayerGui::Get().GetPHeroInfoScreensManager()->IsOpen())
        return;
    CTCQuickAccessMenu* menu;
    if (ParentThing->GetTC(TCI_QUICK_ACCESS_MENU, &menu)) {
        if (!menu->IsActive() && !menu->IsQuitting())
            menu->Activate();
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
