// std::_List_base<CThingCreatureBase*, std::allocator<CThingCreatureBase*> >::~_List_base() -- STLport list base destructor: clear() (free every node, relink
// the sentinel to itself) then deallocate the sentinel.
// Leaf: ??1?$_List_base@PAVCThingCreatureBase@@V?$allocator@PAVCThingCreatureBase@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F09D0, 62 bytes, thiscall, plain `ret`, /O2 (`lea esp,[esp]` loop-head pad; the sentinel
//   pointer is re-read from `this` after every free) -- the same 62 bytes as the landed ~_List_base<CReactionMatch*> 0x004AB420.
// Name: STLport 4.6 header spelling (library-descriptive, EXTRA_RULES 2026-11-20), as 0x004AB420; reloc_bindings binds it here
//   (witness 0x007C36A0 CTCDrainLife::FrameUpdate). Account B's name fix acctB_b12b: B12B 0x0078FD60's pick-any copy of this symbol is byte-EQ here.
//   Respelt from the stand-in ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z (a 0x00436900 clone) onto stlport/fable_containers.h.
#include "stlport/fable_containers.h"
class CThingCreatureBase;
template std::_List_base<CThingCreatureBase*, std::allocator<CThingCreatureBase*> >::~_List_base();
