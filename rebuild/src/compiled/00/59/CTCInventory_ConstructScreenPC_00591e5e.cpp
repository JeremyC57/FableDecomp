// CTCInventory::ConstructScreenPC(NUISystem::CComponent*) -- the PC inventory screen (virtual, ??_7CTCInventory@@6BCTCInventoryBase@NInventory@@@ slot 87): hands this inventory and its parent thing to the UI manager, then builds the PC items list component
// Leaf: ?ConstructScreenPC@CTCInventory@@UAEPAVCComponent@NUISystem@@PAV23@@Z
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00591E5E, length 46 bytes.
// Callees: NUISystem::CManager::GetInstance @ 0x0041E5F2 (called twice, once per virtual call),
//          NUISystem::CManager virtual slots 21 SetInventory (+0x54) and 26 SetPlayerThing (+0x68) (Ego_r.pdb vftable offsets 84 / 104),
//          CTCInventory::GetItemsListUIComponentPC(NUISystem::CComponent*) @ 0x00590F0B.
// Pragma: optimize("s", on) -- the argument is forwarded with a pass-through `push [esp+8]`.
// Name (DEF60 2026-12-08, run inv; was ?ConstructScreenPC@CTCInventory@@QAEPAUCComponent@@PAU2@@Z on a local CTCInventory / CManager model):
//   Ego_r.pdb and FableWin.pdb ?ConstructScreenPC@CTCInventory@@UAEPAVCComponent@NUISystem@@PAV23@@Z (public virtual); engine/CTCInventory.h
//   declares it virtual. The landed constructor 0x00590D32 emits it in vftable slot 87.
// Shape: FableWin's twin (0x02130B97) calls GetInstance, SetInventory(this), GetInstance, CTCBase::GetParentThing (inline in retail: the
//   ParentThing +0x04 read), SetPlayerThing, then GetItemsListUIComponentPC. The shared header's complete class
//   (FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22, the 0x00583A6D Copy recipe) and engine/NUISystem_CManager.h (FABLE_RETAIL_CMANAGER).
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
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CTCInventory.h"
#include "engine/NUISystem_CManager.h"

NUISystem::CComponent* CTCInventory::ConstructScreenPC(NUISystem::CComponent* parent)
{
    NUISystem::CManager::GetInstance()->SetInventory(this);
    NUISystem::CManager::GetInstance()->SetPlayerThing(&GetParentThing());
    return GetItemsListUIComponentPC(parent);
}
