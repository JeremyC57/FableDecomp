// std::vector<std::pair<unsigned long, CDefString> >::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@KVCDefString@@@std@@V?$allocator@U?$pair@KVCDefString@@@std@@@2@@std@@IAEXPAU?$pair@KVCDefString@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00470BF0, 232 bytes, thiscall `ret 14h`; size TU with a frame pointer.
// Identity (proven): its one caller is _M_fill_insert 0x00470A9C of the same vector, landed under that name.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CDefString.h; it had a vector of its own.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefString.h"
template void std::vector<std::pair<unsigned long, CDefString>, std::allocator<std::pair<unsigned long, CDefString> > >::_M_insert_overflow(std::pair<unsigned long, CDefString> *, std::pair<unsigned long, CDefString> const &, std::__false_type const &, unsigned int, bool);
