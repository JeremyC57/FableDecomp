// NInventory::CTCInventoryBase::GetCategoryNameFromAssociation(CThing*) const -- the base's slot-76 default: a copy of the empty string
// Leaf: ?GetCategoryNameFromAssociation@CTCInventoryBase@NInventory@@UBE?AVCWideString@@PAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E7D4D, 21 bytes; size TU. Slot 76 of NInventory::CTCInventoryBase's vtable 0x01253DBC
//   (+0x130) and of nine derived inventory tables; CTCInventoryQuests overrides it (0x0061A3B0).
// Callees: CWideString::CWideString(const CWideString&) @ 0x0099B720 on CWideString::NullString @ 0x013BCA24 (?NullString@CWideString@@2V1@A,
//   public static; Ego_r.pdb + FableWin.pdb `dynamic initializer for 'CWideString::NullString'', initializer 0x01223DA0).
// Shape: a by-value class result: the hidden result pointer is the first stack argument (`mov ecx,[esp+4]`), re-read for the return
//   value (`mov eax,[esp+4]`), `ret 8` for it plus the unused CThing*; `this` is never read.
// Port (agent DEF38, 2026-12-07, R37-1): onto engine/NInventory_CTCInventoryBase.h (FABLE_RETAIL_CTCINVENTORYBASE_VTABLE declares slot
//   76) and fable_string.h (FABLE_RETAIL_CWIDESTRING_NULLSTRING); was the row-local CTCInventoryBase_Retail with the made-up
//   GetEmptyItemText(long) (in no PDB name set). Name: Ego_r.pdb + FableWin.pdb, placed by the header's _VTABLE (DEF37 NAME_FIXES).
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#include "engine/NInventory_CTCInventoryBase.h"

#pragma optimize("s", on)
CWideString NInventory::CTCInventoryBase::GetCategoryNameFromAssociation(CThing* thing) const
{
    return CWideString::NullString;
}
