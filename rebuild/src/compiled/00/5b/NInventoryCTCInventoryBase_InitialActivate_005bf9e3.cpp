// NInventory::CTCInventoryBase::InitialActivate() -- consumes the items and selected-item names restored from a save: re-adds the items, re-selects each named item, then drops both serialised counted pointers
// Leaf: ?InitialActivate@CTCInventoryBase@NInventory@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BF9E3, length 97 bytes. Size TU: `#pragma optimize("s", on)` (`and dword ptr [m],0`).
// Callees: NInventory::CTCInventoryBase::InitialiseInventoryWithItems(const vector<CItem>&) @ 0x005BF8CB,
// CCountedPointer<vector<NInventory::CItem>>::ReleaseData @ 0x005C0511 and CCountedPointer<vector<CCharString>>::ReleaseData @ 0x005C0563
// (manifest "_Dest_val<...COptimisedPrimitive>", byte twins), CTCBase::GetDefinitionManager const @ 0x006869D0,
// CDefinitionManager::GetDefGlobalIndexFromName(const CCharString&) @ 0x009AD410, CTCInventoryBase::SelectItemWithDefIndex @ 0x005BDFB1.
// Shape: each counted pointer is cleared with an inline `Reset(0)` (out-of-line ReleaseData + one zero store of Data);
// the name vector is re-read through the counted pointer every iteration (the calls may touch it).
// Name: NInventory::CTCInventoryBase (RTTI .?AVCTCInventoryBase@NInventory@@, CTCBase slot 5); Ego_r.pdb + FableWin.pdb
//   ?InitialActivate@CTCInventoryBase@NInventory@@UAEXXZ (Ego_r.exe 0x00622A5A).
// Port (agent DEF42, 2026-12-07; F40-1 / F41-1 / F41-2, R41-1): onto engine/NInventory_CTCInventoryBase.h's complete-method model
//   (FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22 + _SERIALISED_PASS27: SerialisedItems +0x78 / SerialisedSelectedItems +0x80
//   typed as their Ego_r.pdb CCountedPointer<vector<NInventory::CItem> > / CCountedPointer<vector<CCharString> >, the OnSerialise 0x005BFD5E
//   form) with the shared fable_string.h CCharString and CGameDefinitionManager.h. The row-local CCharString / CDefinitionManager /
//   NInventory::CItem / CTCInventoryBase stand-ins are gone. Both vector destructors are declared as explicit specializations (out of line
//   at 0x005C1E30 / 0x00414EA0, as OnSerialise), so the pick-any COMDATs this TU emits through Reset(0) -- the two DeleteData deleters
//   (0x005C281C / 0x005C1981) and the ??_G of vector<NInventory::CItem> -- are retail's bodies (the deleters EQ; the ??_G symeq-identical
//   to 0x005C1F03's FableWin self) and the TU no longer defines an expanded ~vector copy. Leaf bytes unchanged.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_SERIALISED_PASS27
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "fable_string.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CGameDefinitionManager.h"
namespace std {
template<> vector<NInventory::CItem>::~vector();
template<> vector<CCharString>::~vector();
}
namespace NInventory {
void CTCInventoryBase::InitialActivate()
{
    if (SerialisedItems.Data) {
        InitialiseInventoryWithItems(*SerialisedItems.Data);
        SerialisedItems.Reset(0);
    }
    if (SerialisedSelectedItems.Data) {
        for (std::vector<CCharString>::iterator it = SerialisedSelectedItems.Data->begin(); it != SerialisedSelectedItems.Data->end(); ++it) {
            long index = GetDefinitionManager().GetDefGlobalIndexFromName(*it);
            if (index > 0)
                SelectItemWithDefIndex(index);
        }
        SerialisedSelectedItems.Reset(0);
    }
}
}
