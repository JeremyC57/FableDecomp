// std::vector<CHeroLogBook::CHeroLogBookEntry>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@IAEXPAVCHeroLogBookEntry@CHeroLogBook@@ABV34@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047C140, 270 bytes, thiscall `ret 14h`.
// Identity (proven): called by CHeroLogBook::AddLogEntry 0x0047AD46 and 0x0047ADD6 and by push_back 0x0047C4C0 of the same vector; three CWideString (Ego_r.pdb).
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, CWideString copy constructor 0x0099B720, __uninitialized_copy 0x0047B670, __uninitialized_fill_n 0x0047B6C0, __destroy_aux 0x0047BAF0.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CHeroLogBook.h; it had a vector of its own.
#include "stlport/fable_containers.h"
#include "engine/CHeroLogBook.h"
template void std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocator<CHeroLogBook::CHeroLogBookEntry> >::_M_insert_overflow(CHeroLogBook::CHeroLogBookEntry *, CHeroLogBook::CHeroLogBookEntry const &, std::__false_type const &, unsigned int, bool);
