//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CTCInventory::GetQuickAccessItemGraphicIndex(long index) -- graphic bank index of the quick-access item in the given slot, 0 for an empty slot
//   Retry (Fable landing session): matched once the vector subscript is the STLport form `*(begin() + n)` -- retail scales the index
//   on its own (`shl ecx,2 ; [ecx+eax]`) / re-reads the element for the call; a bare `first[n]` folds the address into one `lea`.
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00581FA4, length 45 bytes; size-optimised TU with a frame pointer
//   (`optimize("y",off)` + `("s",on)`, `leave`).
//   Callees: GetEngineGraphic(long) 0x005D96A0 (__fastcall by-value CEngineGraphic: result slot in ecx, item type in edx;
//   returns the slot).
//   Ego_r PDB: ?GetQuickAccessItemGraphicIndex@CTCInventory@@QAEJJ@Z.
//   Retail layout: engine/CTCInventory.h is the wider Ego_r.pdb layout (QuickAccessItems at PDB +0x168, 16-byte vectors);
//   the shipped object keeps QuickAccessItems as a 12-byte {first,last,end} vector<long> at 0x148, so `this` is modelled locally.
//   CEngineGraphic is the 14-byte PDB record (BankIndex, AnimStep, RenderSizeX, AdditiveAlpha, Type; sizeof 14,
//   2-byte packed), so the by-value temporary sits at ebp-0Eh in a 16-byte frame.
//   Shape: CEngineGraphic needs a user copy constructor (non-POD): only then does VC7.1 pass a __fastcall
//   hidden result pointer in ecx (argument in edx) and place the temporary at ebp-0Eh; a POD return pushes
//   the pointer and copies the result. The element is tested (`cmp [ecx+eax],0 ; jle`) and re-read for the call; only BankIndex of the
//   returned temporary is used (`mov eax,[eax]`).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005f59c7/respell/00581fa4 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Both Ego_r and FableWin identify this as the const quick-access member.
// Leaf: ?GetQuickAccessItemGraphicIndex@CTCInventory@@QBEJJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CTCINVENTORYITEM_FLAT_GETENGINEGRAPHIC
#include "engine/ETCInterfaceType.h"
#include "engine/CEngineGraphic.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInventoryItem.h"
#pragma optimize("y",off)
#pragma optimize("s",on)
long CTCInventory::GetQuickAccessItemGraphicIndex(long index) const
{
    if (*(QuickAccessItems.begin() + index) > 0)
        return CTCInventoryItem::GetEngineGraphic(*(QuickAccessItems.begin() + index)).BankIndex;
    return 0;
}
