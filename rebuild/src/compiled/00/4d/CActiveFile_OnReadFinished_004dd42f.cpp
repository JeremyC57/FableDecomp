// std::_Rb_tree<long, pair<long const, float>, _Select1st<..>, less<long> >::~_Rb_tree() -- STLport 4.6: clear the tree and free the header node
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJM@std@@U?$_Select1st@U?$pair@$$CBJM@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJM@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD42F, 23 bytes, compiled for size.
// Identity (callee binding): it calls this tree's clear() 0x004DBAD3, whose name rests on the landed operator= 0x004E4EEC. Its callers are the destructor 0x004E27E0 (two members) and
//   the 5-byte ~map 0x004DF96F. No PDB name set lists STLport instances. Was the free function OnReadFinished_10 (the label was propagated).
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#pragma optimize("s", on)
template std::_Rb_tree<long, std::pair<long const, float>, std::_Select1st<std::pair<long const, float> >, std::less<long>, std::allocator<std::pair<long const, float> > >::~_Rb_tree();
