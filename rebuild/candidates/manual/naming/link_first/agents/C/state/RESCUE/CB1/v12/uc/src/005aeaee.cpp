// CTCInventoryTrade::RefreshSellDescriptionsPC(NUISystem::CComponent* parent) -- replaces the description child of every sellable item entry with a freshly built trade description and adds it to the PC description viewport
// Leaf: ?RefreshSellDescriptionsPC@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members PInfo->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005AEAEE, 272 bytes (0x110, no padding: /Os TU), thiscall `ret 4`. One caller
//   (0x005B07A8). Twin of RefreshBuyDescriptionsPC 0x005AE9DE (ItemsToBuy, the buy description name, buying=true).
// Identity: Ego_r.pdb ?RefreshSellDescriptionsPC@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@@Z (one CComponent*
//   argument, `ret 4`); the catalog's "CTCInventoryTrade_DisplaySellItem" is descriptive.
// Pragmas: `#pragma optimize("s", on)` + `#pragma optimize("y", off)` (frame pointer and `leave`, no alignment padding:
//   the size-optimised GUI TU).
// Callees: CCharString(const char*, long) 0x0099EBF0, CCharString(const CCharString&) 0x0099EC30, NUISystem::CDeletion()
//   0x0042BED4 / CDeletion(const CDeletion&) 0x0042CD84, list<CComponent*>::~list 0x0042ABCA (the inlined ~CDeletion),
//   CTCInventoryTrade::ConstructTradeDescription 0x005AD571, CCountedPointer<CComponent>(CComponent*) 0x00429C15 /
//   ~CCountedPointer 0x004291DE, _Rb_global<bool>::_M_increment 0x004292C0 (out of line under /Os); virtual
//   CComponent::FindChild (slot 3), AddChild (slot 60), SetDeletion (slot 62), SetName (slot 83), AddPositionChild
//   (slot 124), CViewport::AddFakeChild (slot 142); "PC_DESCRIPTION_VIEWPORT" 0x012370F4, the sell-item description
//   name CCharString 0x013B8B7C (GetSellItemDescriptionString).
// Layout: local model -- the engine header CTCInventoryTrade.h is the Ego_r layout (16-byte maps, 12-byte lists), retail
//   STLport containers are 12 bytes: ItemsToBuy map<CComponent*, pair<long,long> > +0x144, ItemsToSell +0x150,
//   PCurrentOpenTradeMenu +0x224 (Ego_r +0x274 less nine 4-byte container shrinks). NUISystem::CDeletion is
//   { EDeletionMethod Method; list<CComponent*> AssociatedParents; } (8 bytes).
// Shape: the viewport lookup takes a by-value CCharString built in its argument slot; the loop walks the map with the
//   out-of-line `_M_increment`; each entry's old description is found by name (a by-value copy of the static name),
//   marked for deletion through a by-value CDeletion copy, and replaced by a counted pointer to the new description,
//   which is position-added to `parent`, renamed, added as the entry's child and handed to the viewport. The scope's
//   counted pointer and deletion object die at the end of the `if` (the deletion's dtor is only its list member).
// Name fix (agentNF 2026-11-10): 0x004291DE is CCountedPointer<NUISystem::CComponent>::ReleaseData (the destructor is the 5-byte
//   `jmp` COMDAT 0x00429C53; Ego_r.pdb ??1 is 5 bytes): FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (engine/CCountedPointer.h).
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013B8B7C SELL_ITEM_DESC_STRING (anonymous namespace; initializer 0x0121AA00), was g_SellItemDescriptionString.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_BUYITEMPC
#define FABLE_RETAIL_CTCINVENTORYTRADE_TRADEDESCRIPTION
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CLOTHING_TREE_ITERATOR_SPEED_PASS33
#pragma optimize("s", on)
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCInventoryTrade.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/NUISystem_CViewport.h"

namespace { extern CCharString SELL_ITEM_DESC_STRING; }                                       // 0x013B8B7C

void CTCInventoryTrade::RefreshSellDescriptionsPC(NUISystem::CComponent* parent)
{
    NUISystem::CViewport* viewport =
        static_cast<NUISystem::CViewport*>(PCurrentOpenTradeMenu->FindChild(CCharString("PC_DESCRIPTION_VIEWPORT")));
    for (std::map<NUISystem::CComponent*, std::pair<long, long> >::iterator it = ItemsToSell.begin();
         it != ItemsToSell.end(); ++it) {
        NUISystem::CComponent* oldDescription = (*it).first->FindChild(SELL_ITEM_DESC_STRING);
        if (oldDescription != 0) {
            NUISystem::CDeletion deletion;
            deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
            oldDescription->SetDeletion(deletion);
            CCountedPointer<NUISystem::CComponent> description(ConstructTradeDescription((*it).second.first, 1, false, false));
            parent->AddPositionChild(description.Get());
            description->SetName(SELL_ITEM_DESC_STRING);
            (*it).first->AddChildDynamically(description);
            viewport->AddFakeChild(description.Get());
        }
    }
}
