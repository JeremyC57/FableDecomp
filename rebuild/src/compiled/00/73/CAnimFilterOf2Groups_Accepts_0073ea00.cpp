// CAnimFilterOf2Groups::operator()(const CAnimationEntry&) const -- vftable slot 0: the entry is accepted when the CRC of its group name
//   (global def string table) equals either of the filter's two stored group CRCs.
// Leaf: ??RCAnimFilterOf2Groups@@UBE_NABVCAnimationEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073EA00, length 63 bytes; vftable 0x01267578 slot 0 (RTTI .?AVCAnimFilterOf2Groups@@).
//   Ego_r 0x007535E0 + FableWin 0x024B94F0 ??RCAnimFilterOf2Groups@@UBE_NABVCAnimationEntry@@@Z.
// Callees: CDefStringTable::GetStringCRC 0x009D4A20 on GDefStringTable 0x013CA828 (CDefString::GetCRC, inline here: the entry's GroupName
//   at +8, read again before the second lookup).
// Respell (editor ED2, 2026-12-23): was the made-up ?Accepts@CAnimFilterOf2Groups@@UAEJABUCAnimInfo@@@Z on row-local models; now the PDB member on
//   the shared headers, as its sibling 0x0073E940. Same bytes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include <string.h>
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimFilterOf2Groups.h"

bool CAnimFilterOf2Groups::operator()(const CAnimationEntry& entry) const
{
    return entry.GroupName.GetCRC() == Group1CRC || entry.GroupName.GetCRC() == Group2CRC;
}
