// CTCInventoryTrade::RefreshDescriptions() -- replaces the description child of every buy and sell item entry with a freshly built trade description and hands each to the scrolling text-area viewport
// Leaf: ?RefreshDescriptions@CTCInventoryTrade@@QAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members PInfo->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005AE6AF, 444 bytes (0x1BC, no padding: /Os TU), thiscall, plain `ret`.
// Identity: Ego_r.pdb ?RefreshDescriptions@CTCInventoryTrade@@QAEXXZ -- the console form of the PC pair
//   RefreshBuyDescriptionsPC 0x005AE9DE / RefreshSellDescriptionsPC 0x005AEAEE (no position parent, the viewport comes
//   from the first base component); the catalog's "CTCInventoryTrade_UpdateTradeDescriptions" is descriptive.
// Pragmas: `#pragma optimize("s", on)` + `#pragma optimize("y", off)` (frame pointer and `leave`, no alignment padding).
// Callees: CCharString(const char*, long) 0x0099EBF0, CCharString(const CCharString&) 0x0099EC30, NUISystem::CDeletion()
//   0x0042BED4 / CDeletion(const CDeletion&) 0x0042CD84, list<CComponent*>::~list 0x0042ABCA (the inlined ~CDeletion),
//   CTCInventoryTrade::ConstructTradeDescription 0x005AD571, CCountedPointer<CComponent>(CComponent*) 0x00429C15 /
//   ~CCountedPointer 0x004291DE, _Rb_global<bool>::_M_increment 0x004292C0 (out of line under /Os); virtual
//   CComponent::FindChild (slot 3), AddChild (slot 60), SetDeletion (slot 62), SetName (slot 83), CViewport::AddFakeChild
//   (slot 142); "UI_SCROLLING_VIEWPORT_TEXT_AREA" 0x01237550, the buy / sell item description name CCharStrings
//   0x013B8B80 / 0x013B8B7C (GetBuyItemDescriptionString / GetSellItemDescriptionString).
// Layout: local model -- the engine header CTCInventoryTrade.h is the Ego_r layout (16-byte maps, 12-byte lists), retail
//   STLport containers are 12 bytes: CTCInventoryBase::Components vector<CComponent*> +0x0c (as the landed
//   CTCInventoryExperience rows), ItemsToBuy map<CComponent*, pair<long,long> > +0x144, ItemsToSell +0x150.
//   NUISystem::CDeletion is { EDeletionMethod Method; list<CComponent*> AssociatedParents; } (8 bytes).
// Shape: the two PC loops back to back over one viewport (found through a by-value CCharString built in its argument
//   slot); `this` stays in edi (the viewport takes the frame word the PC forms give `this`), so the static names
//   are pushed as immediates rather than hoisted. Per entry: find the old description by name, mark it for deletion
//   through a by-value CDeletion copy, build the new one into a counted pointer, rename it, add it as the entry's
//   child and hand it to the viewport.
// Name fix (agentNF 2026-11-10): 0x004291DE is CCountedPointer<NUISystem::CComponent>::ReleaseData (the destructor is the 5-byte
//   `jmp` COMDAT 0x00429C53; Ego_r.pdb ??1 is 5 bytes): FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (engine/CCountedPointer.h).
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013B8B80 BUY_ITEM_DESC_STRING (anonymous namespace; initializer 0x0121AA1D), was g_BuyItemDescriptionString.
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

namespace { extern CCharString BUY_ITEM_DESC_STRING; }                                        // 0x013B8B80
namespace { extern CCharString SELL_ITEM_DESC_STRING; }                                       // 0x013B8B7C

void CTCInventoryTrade::RefreshDescriptions()
{
    NUISystem::CViewport* viewport =
        static_cast<NUISystem::CViewport*>(Components[0]->FindChild(CCharString("UI_SCROLLING_VIEWPORT_TEXT_AREA")));
    for (std::map<NUISystem::CComponent*, std::pair<long, long> >::iterator it = ItemsToBuy.begin();
         it != ItemsToBuy.end(); ++it) {
        NUISystem::CComponent* oldDescription = (*it).first->FindChild(BUY_ITEM_DESC_STRING);
        if (oldDescription != 0) {
            NUISystem::CDeletion deletion;
            deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
            oldDescription->SetDeletion(deletion);
            CCountedPointer<NUISystem::CComponent> description(ConstructTradeDescription((*it).second.first, 1, true, false));
            description->SetName(BUY_ITEM_DESC_STRING);
            (*it).first->AddChildDynamically(description);
            viewport->AddFakeChild(description.Get());
        }
    }
    for (std::map<NUISystem::CComponent*, std::pair<long, long> >::iterator it2 = ItemsToSell.begin();
         it2 != ItemsToSell.end(); ++it2) {
        NUISystem::CComponent* oldDescription = (*it2).first->FindChild(SELL_ITEM_DESC_STRING);
        if (oldDescription != 0) {
            NUISystem::CDeletion deletion;
            deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
            oldDescription->SetDeletion(deletion);
            CCountedPointer<NUISystem::CComponent> description(ConstructTradeDescription((*it2).second.first, 1, false, false));
            description->SetName(SELL_ITEM_DESC_STRING);
            (*it2).first->AddChildDynamically(description);
            viewport->AddFakeChild(description.Get());
        }
    }
}
