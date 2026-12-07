// CAnimFilterOfGroup::operator()(const CAnimationEntry&) const -- vftable slot 0: the entry is accepted when the CRC of its group name (global
//   def string table) equals the filter's GroupCRC.
// Leaf: ??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073E940, length 33 bytes, thiscall, `ret 4`; vftable 0x01267568 slot 0 (RTTI
//   .?AVCAnimFilterOfGroup@@). Ego_r 0x005269B0 + FableWin 0x01DD3490 ??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z.
// Callees: CDefStringTable::GetStringCRC 0x009D4A20 on GDefStringTable 0x013CA828 (CDefString::GetCRC, Ego_r / FableWin
//   ?GetCRC@CDefString@@QBEKXZ, inline here: the entry's GroupName at +8).
// Port + respell (agent BEH43, run uAF; landing beh42 ruling 5): was ?Accepts@CAnimFilterOfGroup@@UAEJABUCAnimInfo@@@Z (made-up member name,
//   long return, non-const, row-local CAnimInfo / CAnimFilterOfGroup / CDefStringTable models); now the PDB member on the shared headers
//   engine/CAnimFilterOfGroup.h (declares the slot) and engine/CAnimationEntry.h. The bool compare compiles to `sub ; neg ; sbb ; inc`.
// CDefString::GetCRC is the header's inline body (the declaration-only CDEFSTRING_TRANSFER opt-in plus the LOADBINARY_PASS29 gate that
//   carries it; no other effect in this TU).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include <string.h>
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimFilterOfGroup.h"

bool CAnimFilterOfGroup::operator()(const CAnimationEntry& entry) const
{
    return entry.GroupName.GetCRC() == GroupCRC;
}
