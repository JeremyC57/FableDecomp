// std::_Rb_tree<unsigned long, pair<unsigned long const, unsigned long> >::clear() -- STLport 4.6: erase every node from the root and reset the header
// Leaf: ?clear@?$_Rb_tree@KU?$pair@$$CBKK@std@@U?$_Select1st@U?$pair@$$CBKK@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00430046, 41 bytes, compiled for size.
// Identity (best evidence, one source): landed 0x004312B4 and 0x00432A35 bind exactly this name.
//   No PDB name set lists STLport instances. Was the stand-in ?OnKill@T@@QAEXXZ.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<unsigned long, std::pair<unsigned long const, unsigned long>, std::_Select1st<std::pair<unsigned long const, unsigned long> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > >::clear();
