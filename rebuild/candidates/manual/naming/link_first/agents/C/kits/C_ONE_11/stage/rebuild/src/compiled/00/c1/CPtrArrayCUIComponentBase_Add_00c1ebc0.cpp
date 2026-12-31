// CPtrArray<CUIComponentBase*>::Add(CUIComponentBase* value) -- grow by one slot when full, store at the count, bump the count
// Leaf: ?Add@?$CPtrArray@PAUCSample@@@@QAEXPAUCSample@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00c1ebc0, 39 bytes, thiscall, `ret 4`.
// Callees: CPtrArray<CUIComponentBase*>::Grow(unsigned long) 0x00C1EB30 (thiscall, slot count 1).
// Shape (family L123): the full test is `capacity - count == 0` (`mov ; sub ; jne`), the count re-read for the store and
//   the increment (as the landed AddBlend 0x00C1E780's inline Add).
// The callee Grow 0x00C1EB30 is that of the array of samples; the landed Remove 0x00C1EBF0 next to it is the same array's. The body is Add of libpk/CPtrArray.h.
#include "libpk/CPtrArray.h"

struct CSample;
template void CPtrArray<CSample*>::Add(CSample*);
