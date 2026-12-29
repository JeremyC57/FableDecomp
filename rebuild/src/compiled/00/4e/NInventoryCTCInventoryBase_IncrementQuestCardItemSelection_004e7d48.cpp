// NInventory::CTCInventoryBase::IncrementQuestCardItemSelection() -- no quest-card selection by default (empty, `ret`)
// Leaf: ?IncrementQuestCardItemSelection@CTCInventoryBase@NInventory@@UAEXXZ
// Identity: slot 71 of NInventory::CTCInventoryBase's own vtable 0x01253DBC (the body sits at that slot in 10 vtables, all CTCInventoryBase
//   or derived); engine/NInventory_CTCInventoryBase.h FABLE_RETAIL_CTCINVENTORYBASE_VTABLE lists the class's virtuals in retail slot order
//   and names slot 71 IncrementQuestCardItemSelection; the Xbox 360 Test PDB order aligned on the TLC-named slots agrees; Ego_r/FableWin name set: ?IncrementQuestCardItemSelection@CTCInventoryBase@NInventory@@UAEXXZ.
// Size mode: 0x004E7D48 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTHING
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CTCInventoryBase::IncrementQuestCardItemSelection()
{
}
}
