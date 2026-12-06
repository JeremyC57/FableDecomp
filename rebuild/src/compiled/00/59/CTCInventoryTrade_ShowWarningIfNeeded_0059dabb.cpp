// CTCInventoryTrade::ShowWarningIfNeeded() -- after a trade: hands a pending trophy use to the hero's inventory component (OnItemSelected
// with the "from the shop" flag) and clears it, or, when flagged, shows the "weapon held" shop warning as a subtitle
// Leaf: ?ShowWarningIfNeeded@CTCInventoryTrade@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059DABB, 199 bytes. Frame-pointer size TU: optimize("y",off) + ("s",on), placed BEFORE the
//   row includes as HEAD and the landed same-TU sibling 0x0059F304 do (not F519-3): then the inline CThing::HasTC pick-any copy compiles as in
//   0x0059F304's object (byte-identical; after the includes it is a new 8-byte /O2 copy, NEQ at 0x004118C0). Only engine/CVectorMap.h comes
//   first, with the PASS26 LowerBound instance, so that copy is the /O2 one retail has at 0x0040F020 (EQ; RN-DEF2-3).
// Name: Ego_r.pdb 0x00609C4D / FableWin.pdb 0x0231C570 ?ShowWarningIfNeeded@CTCInventoryTrade@@QAEXXZ (public, non-virtual; declared by the
//   add-only opt-in FABLE_RETAIL_CTCINVENTORYTRADE_SHOWWARNINGIFNEEDED in engine/CTCInventoryTrade.h). HEAD defined the made-up
//   ?ShowWarningIfNeeded@CTCInventoryTrade@NInventory@@QAEXXZ (a row-local NInventory::CTCInventoryTrade) on local CThing / CTCInventory /
//   CPlayerGui / CTBaseSingletonNoDefaultAlloc / CDisplayEngine_Retail models (NAME_FIXES PRIORITY def5).
// Members: CTCBase::ParentThing +0x04; CTCInventoryTrade WarningNeeded +0x178 / TrophyUseNeeded +0x17C (engine/CTCInventoryTrade.h retail branch).
// Callees: CThing::GetTC<CTCInventory> (FABLE_RETAIL_CTHING_GETTC_EXPANDED: std::bitset<274>::test 0x00410DE0 out of line,
//   FABLE_RETAIL_STLP_BITSET_TEST_DECL, and CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020; TCI_INVENTORY = 0x11);
//   CTCInventory slot 33 ?OnItemSelected@CTCInventory@@UAEXJAA_N@Z (+0x84, FABLE_RETAIL_CTCINVENTORY_ITEMSELECTED: the trophy def index and the
//   flag by reference); CCharString(const char*, long) 0x0099EBF0 ("TEXT_GUI_SHOP_WEAPON_HELD_WARNING") / ~CCharString 0x0099EAE0;
//   ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ 0x004C7A70 (HEAD: the stand-in ?GetDisplayEngine@CThing@@QAEPAUCDisplayEngine_Retail@@XZ)
//   and the inline CMainGameComponent::PeekCutSceneMainFont (PCutSceneMainFont +0x1614C); CPlayerGui::Get (PClass 0x013B8790) +
//   GetSubtitleRenderer (+0x18) -> ?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCCharString@@KM_N2@Z 0x00492ED1.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_ITEMSELECTED
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_SHOWWARNINGIFNEEDED
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT_CHAR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
// LowerBound 0x0040F020 (60 bytes) is the /O2 copy: FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26 defines the
//   CVectorMap<ETCInterfaceType, CTCBase*> instance, included before the size pragmas (the landed same-TU 0x005ACEDA form).
#define FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26
#include "engine/CVectorMap.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryTrade.h"
#include "engine/CTCInventory.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerGui.h"

void CTCInventoryTrade::ShowWarningIfNeeded()
{
    if (TrophyUseNeeded != -1) {
        bool from_shop = true;
        CTCInventory* ptc_inventory;
        if (ParentThing->GetTC(TCI_INVENTORY, &ptc_inventory))
            ptc_inventory->OnItemSelected(TrophyUseNeeded, from_shop);
        TrophyUseNeeded = -1;
        WarningNeeded = false;
    } else if (WarningNeeded) {
        WarningNeeded = false;
        CCharString warning("TEXT_GUI_SHOP_WEAPON_HELD_WARNING");
        const CMainGameComponent& component = ParentThing->PeekComponent();
        CPlayerGui::Get().GetSubtitleRenderer().SetText(component.PeekCutSceneMainFont(), warning, 0x122, 0.0f, true, true);
    }
}
