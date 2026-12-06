// CTCInventoryTrade::DeleteComponents() -- deletes the trade screen's currently open trade menu component (and drops it from the
// Components list), then has the front-end manager clear its bastard child and action params, and clears the global front-end node list
// Leaf: ?DeleteComponents@CTCInventoryTrade@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059C8AE, 68 bytes; the size-optimised trade TU (`and dword ptr [esi+224h],0`).
// Name: Ego_r.pdb ?DeleteComponents@CTCInventoryTrade@@QAEXXZ (public; engine/CTCInventoryTrade.h _CLOSEINVENTORY declares it); the table
//   already binds this spelling at 0x0059C8AE (witness 0x005AE972). Was ?DeleteComponents@CTCInventoryTrade_Retail@@QAEXXZ on a row-local
//   model ("CTCInventoryTrade_Retail": the header used to sit 0x50 above retail; its retail branch now has PCurrentOpenTradeMenu +0x224).
// Members: NInventory::CTCInventoryBase::Components +0x0C (vector<NUISystem::CComponent*>, FABLE_RETAIL_CTCINVENTORYBASE; pop_back is
//   `add dword ptr [esi+10h],-4`), PCurrentOpenTradeMenu +0x224 (deleted through CComponent's virtual destructor: `push 1 ; call [eax]`).
// Callees: NUISystem::CManager::GetInstance 0x0041E5F2 (__fastcall, twice) and its virtual slots 37 (+0x94) ClearBastardChild and 29 (+0x74)
//   ClearActionParams (engine/NUISystem_CManager.h: 11 CObservable slots, then GetMouseDisabled at 11 .. ClearActionParams at 29,
//   SetNumberAugmentations .. GetLayer at 30..36, ClearBastardChild at 37), and NUISystem::CList::GPreviousSelected 0x013B8A98 (the
//   static list of previously selected lists, engine/NUISystem_CList.h; table line witness 0x005E41E0) cleared by the out-of-line STLport
//   _List_base::clear 0x004855A3 (tail jump; the landed row's Leaf, as ClearPreviousSelected 0x0048573D). HEAD named these two through
//   the made-up ?g_frontEndNodeList@@3UCNodeList@@A / ?clear@CNodeList@@QAEXXZ.
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_CLOSEINVENTORY
#define FABLE_RETAIL_CTCINVENTORYBASE
#include "engine/CTCInventoryTrade.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CManager.h"
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT   // RN-DEF2-1 (def7): NUISystem::CList::GPreviousSelected 0x013B8A98 is the protected static (Ego_d 1V); outside the class through FableWin's public fastcall accessor GetPreviousSelected (inline)
#include "engine/NUISystem_CList.h"
#pragma optimize("s", on)

void CTCInventoryTrade::DeleteComponents()
{
    if (PCurrentOpenTradeMenu) {
        delete PCurrentOpenTradeMenu;
        Components.pop_back();
        PCurrentOpenTradeMenu = 0;
    }
    NUISystem::CManager::GetInstance()->ClearBastardChild();
    NUISystem::CManager::GetInstance()->ClearActionParams();
    NUISystem::CList::GetPreviousSelected().clear();
}
