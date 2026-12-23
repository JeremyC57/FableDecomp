// std::vector<std::vector<std::pair<long, long> > >::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@V?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@V?$allocator@V?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC0A3, 35 bytes, thiscall; size TU
// Identity: its only caller is the landed _M_insert_overflow 0x005BC0FB of this vector, which binds this spelling.
// Callees: __destroy_aux<vector<pair<long, long> >*> 0x005BBDCC, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<std::vector<std::pair<long, long> > >::_M_clear();
