// NInventory::CTCInventoryBase::SetNumberOfSelectedItemOwned(long itemDefIndex) -- for the highlighted item def, stores the selected category's per-slot maximum and how many the living hero owns across its three inventory components
// Leaf: ?SetNumberOfSelectedItemOwned@CTCInventoryBase@NInventory@@IAEXJ@Z
// Flags: none
// Retail 0x005BE284, 301 bytes, `ret 4`. Frame-pointer size TU: optimize("s", on), as the landed same-TU sibling
//   GetInventoryShoppingValidity 0x005BE119.
// Callees: CTCInventoryBase::GetSelectedCategory 0x005BCACE, CCategory::GetHighlightedItemMaxInCategory 0x005BD993,
//   CTCBase::PeekPlayerManager 0x00686D50, CPlayerManager::GetMainPlayer() const 0x00449960, CPlayer::PeekPControlledCreature
//   0x00487DD0, IS_THING_ALIVE<const CThingPlayerCreature*> 0x0043DBF0 (__fastcall), std::bitset<274>::test 0x00410DE0 + the
//   const CVectorMap LowerBound 0x004365B0 (inline PeekTC: TCI_INVENTORY, TCI_INVENTORY_WEAPONS, TCI_INVENTORY_CLOTHING),
//   CTCInventoryBase::GetNumberOfItemsOfTypeInInventory(long) const 0x005BDF08.
// Layout (Ego_r.pdb names): HighlightedItemNumOwned +0x2C, HighlightedItemMaxOwned +0x30.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_NINVENTORY_CCATEGORY_ACCESSORS
#define FABLE_RETAIL_NINVENTORY_CCATEGORY_HIGHLIGHTEDITEMMAX
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#include "fable_string.h"
#include "engine/CThing.h"
#pragma optimize("s", on)
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/NInventory_CTCInventoryBase.h"

#include "engine/ThingAlive.h"      // out of line, as Fable.exe calls it (0x0043DBF0): VC7.1 then knows the reference is not kept and holds the hero in a register

namespace NInventory {
void CTCInventoryBase::SetNumberOfSelectedItemOwned(long itemDefIndex)
{
    HighlightedItemMaxOwned = 1;
    HighlightedItemNumOwned = 0;
    if (itemDefIndex > 0) {
        CCategory* category = GetSelectedCategory();
        if (category)
            HighlightedItemMaxOwned = category->GetHighlightedItemMaxInCategory();
        long owned = 0;
        const CThingPlayerCreature* hero = PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
        if (IS_THING_ALIVE(hero)) {
            const CTCInventoryBase* inventory;
            if (hero->PeekTC(TCI_INVENTORY, &inventory))
                owned = inventory->GetNumberOfItemsOfTypeInInventory(itemDefIndex);
            if (hero->PeekTC(TCI_INVENTORY_WEAPONS, &inventory))
                owned += inventory->GetNumberOfItemsOfTypeInInventory(itemDefIndex);
            if (hero->PeekTC(TCI_INVENTORY_CLOTHING, &inventory))
                owned += inventory->GetNumberOfItemsOfTypeInInventory(itemDefIndex);
        }
        HighlightedItemNumOwned = owned;
    }
}
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
