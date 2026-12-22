// std::_Rb_tree<void*, pair<void* const, float> >::~_Rb_tree() -- STLport 4.6: clear the tree and free the header node
// Leaf: ??1?$_Rb_tree@PAXU?$pair@QAXM@std@@U?$_Select1st@U?$pair@QAXM@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXM@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DD4DB, 23 bytes, compiled for size.
// Identity (best evidence, one source): calls this tree's clear() 0x004DBB91; CTCHaste's deleting destructor 0x004E2B68 calls it on member +0x18 = Multipliers (Ego_r.pdb).
//   No PDB name set lists STLport instances. Was the stand-in ??1list_T_004dd4db@std@@QAE@XZ.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template std::_Rb_tree<void*, std::pair<void* const, float>, std::_Select1st<std::pair<void* const, float> >, std::less<void*>, std::allocator<std::pair<void* const, float> > >::~_Rb_tree();
