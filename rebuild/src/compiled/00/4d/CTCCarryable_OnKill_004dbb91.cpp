// std::_Rb_tree<void*, pair<void* const, float> >::clear() -- STLport 4.6: erase every node from the root and reset the header
// Leaf: ?clear@?$_Rb_tree@PAXU?$pair@QAXM@std@@U?$_Select1st@U?$pair@QAXM@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXM@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DBB91, 41 bytes, compiled for size.
// Identity (best evidence, one source): landed 0x00580658 binds exactly this name; map<void*, float> = CTCHaste::Multipliers (Ego_r.pdb).
//   No PDB name set lists STLport instances. Was the stand-in ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<void*, std::pair<void* const, float>, std::_Select1st<std::pair<void* const, float> >, std::less<void*>, std::allocator<std::pair<void* const, float> > >::clear();
