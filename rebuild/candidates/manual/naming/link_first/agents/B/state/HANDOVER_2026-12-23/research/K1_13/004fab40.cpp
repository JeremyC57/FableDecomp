// C2DBoxI::Overlapping(const C2DBoxI&) const -- separating-axis overlap test of two integer boxes
// Leaf: ?Overlapping@C2DBoxI@@QBE_NABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FAB40, 157 bytes, no callees. Name: Ego_r.pdb 0x004CE520 and FableWin.pdb.
// Shape: one conjunction of the two axes. Returned as an expression it gives the full `mov eax,1` / `xor eax,eax`; an `if` with `return true` gives `mov al,1`.
//   Per axis: |centre - other.centre| <= halfExtent + other.halfExtent; the halves are signed `/ 2`.
#include <stdlib.h>
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_OVERLAPPING
#include "engine/C2DBoxI.h"

bool C2DBoxI::Overlapping(const C2DBoxI& other) const
{
    return abs((TLX + (BRX - TLX) / 2) - (other.TLX + (other.BRX - other.TLX) / 2)) <= (BRX - TLX) / 2 + (other.BRX - other.TLX) / 2 &&
           abs((TLY + (BRY - TLY) / 2) - (other.TLY + (other.BRY - other.TLY) / 2)) <= (BRY - TLY) / 2 + (other.BRY - other.TLY) / 2;
}
