// CCreatureAction_SheatheItemToInventory_ForEnflame::PerformAction() -- the override only runs the base sheathe action: a tail call (`jmp`) to
//   CCreatureAction_SheatheItemToInventory::PerformAction @ 0x0069F4F0
// Leaf: ?PerformAction@CCreatureAction_SheatheItemToInventory_ForEnflame@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069F740, 5 bytes: `jmp 0x0069F4F0`.
// Identity (naming kit n03, 2026-12-15): slot 3 of the class's retail vftable 0x0125C95C (rtti-vtables.tsv), Ego_r.pdb + FableWin.pdb
//   ?PerformAction@CCreatureAction_SheatheItemToInventory_ForEnflame@@UAEXXZ; the callee 0x0069F4F0 is the landed ?PerformAction@CCreatureAction_SheatheItemToInventory@@UAEXXZ
//   (the table's witness 0x0069EF80 binds the same name).
// Port (naming kit n03): was a free extern "C" forwarder stand-in (`_CCreatureAction_SheatheItemToInventory_ForEnflame_PerformAction` calling `_ForwardTarget_0069f4f0`);
//   now the member on the shared class header, calling the base member non-virtually.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORENFLAME_CLASS
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORENFLAME_VIRTUALS
#include "engine/CCreatureAction_SheatheItemToInventory.h"
#include "engine/CCreatureAction_SheatheItemToInventory_ForEnflame.h"

void CCreatureAction_SheatheItemToInventory_ForEnflame::PerformAction()
{
    CCreatureAction_SheatheItemToInventory::PerformAction();
}
