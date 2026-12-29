// NInventory::CTCInventoryBase::SetBuildingThing(CThing* thing) -- set the building (shop / house) thing this inventory screen belongs to
// Leaf: ?SetBuildingThing@CTCInventoryBase@NInventory@@QAEXPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC4CB, 13 bytes (`mov eax,[esp+4] ; mov [ecx+0B8h],eax ; ret 4`).
// Name (CX1 link-first, 2026-12-19): Ego_r.pdb 0x0061F351 + FableWin.pdb 0x02368B5D ?SetBuildingThing@CTCInventoryBase@NInventory@@QAEXPAVCThing@@@Z
//   (both PDBs place it right after GetBuildingThing, as retail does: 0x005BC4C4, then this row); it writes pBuildingThing (+0xB8, Ego_r.pdb
//   member), the member GetBuildingThing 0x005BC4C4 reads. Its caller 0x00773B20 passes the shop thing through the trade inventory.
//   Now the member on the shared engine/NInventory_CTCInventoryBase.h (FABLE_RETAIL_CTCINVENTORYBASE_SETBUILDINGTHING, declaration only).
//   Was a free __fastcall stand-in over a row-local pad struct with a propagated CObservable label, a spelling another row also defined.
// Size mode: 0x005BC4CB is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORYBASE_SETBUILDINGTHING
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NInventory_CTCInventoryBase.h"

void NInventory::CTCInventoryBase::SetBuildingThing(CThing* thing)
{
    pBuildingThing = thing;
}
