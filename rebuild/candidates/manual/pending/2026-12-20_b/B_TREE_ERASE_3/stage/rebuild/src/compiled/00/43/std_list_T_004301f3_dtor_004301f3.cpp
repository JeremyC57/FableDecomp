// std::_Rb_tree<unsigned long, pair<unsigned long const, unsigned long> >::~_Rb_tree() -- STLport 4.6: clear the tree and free the header node
// Leaf: ??1?$_Rb_tree@KU?$pair@$$CBKK@std@@U?$_Select1st@U?$pair@$$CBKK@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004301F3, 23 bytes, compiled for size.
// Identity (best evidence, one source): calls this tree's clear() 0x00430046 and frees the header.
//   No PDB name set lists STLport instances. Was the stand-in ??1list_T_004301f3@std@@QAE@XZ.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template std::_Rb_tree<unsigned long, std::pair<unsigned long const, unsigned long>, std::_Select1st<std::pair<unsigned long const, unsigned long> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > >::~_Rb_tree();
