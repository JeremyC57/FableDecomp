// CTCInventory::ConstructScreen(NUISystem::CComponent*) -- the console inventory screen (virtual, ??_7CTCInventory@@6BCTCInventoryBase@NInventory@@@ slot 77): builds the items list component
// Leaf: ?ConstructScreen@CTCInventory@@UAEPAVCComponent@NUISystem@@PAV23@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005907A6, 5 bytes: `jmp 0x00590235` (CTCInventory::GetItemsListUIComponent, the tail call).
// Name (DEF60 2026-12-08, run inv; was the made-up extern "C" forwarder _CTCInventory_ConstructScreen -> ForwardTarget_00590235):
//   Ego_r.pdb and FableWin.pdb ?ConstructScreen@CTCInventory@@UAEPAVCComponent@NUISystem@@PAV23@@Z (public virtual); engine/CTCInventory.h declares it
//   virtual. The landed constructor 0x00590D32 emits it in vftable slot 77; FableWin's ConstructScreen calls GetItemsListUIComponent with its argument.
// Shape: the shared header's complete class (FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22, the 0x00583A6D Copy recipe).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CTCInventory.h"

NUISystem::CComponent* CTCInventory::ConstructScreen(NUISystem::CComponent* parent)
{
    return GetItemsListUIComponent(parent);
}
