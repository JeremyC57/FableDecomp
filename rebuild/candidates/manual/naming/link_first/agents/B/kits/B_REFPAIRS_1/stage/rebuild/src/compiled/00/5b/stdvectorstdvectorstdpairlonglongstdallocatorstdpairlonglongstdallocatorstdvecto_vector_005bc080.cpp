// std::vector<std::vector<std::pair<long, long> > >::~vector() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ??1?$vector@V?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@V?$allocator@V?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC080, 35 bytes, thiscall; size TU
// Identity: called by 0x005B76D1 and 0x005B8743, which bind this spelling. Twin: _M_clear 0x005BC0A3. FableWin.pdb has it.
// Callees: __destroy_aux<vector<pair<long, long> >*> 0x005BBDCC, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template std::vector<std::vector<std::pair<long, long> > >::~vector();
