// std::vector<ThingLList>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@UThingLList@@V?$allocator@UThingLList@@@std@@@std@@IAEXPAUThingLList@@ABU3@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052A960, 259 bytes, thiscall `ret 14h`.
// Identity (proven): its one caller is _M_fill_insert 0x0052B150 of vector<ThingLList>, the type of CThingManager::UpdateLists (Ego_r.pdb).
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/ThingLList.h; it had a vector of its own.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/ThingLList.h"
template void std::vector<ThingLList, std::allocator<ThingLList> >::_M_insert_overflow(ThingLList *, ThingLList const &, std::__false_type const &, unsigned int, bool);
