// std::_Rb_tree<EClothingSuitPart, pair<EClothingSuitPart const, bool> >::clear() -- STLport 4.6 (stlport/fable_map.h), explicit instantiation
// Leaf: ?clear@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BAC05, 38 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_RBTREE_1; best evidence, one source): the retail caller(s) 0x005BB090 (this kit's ~_Rb_tree of the same tree) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/EClothingSuitPart.h"

#pragma optimize("s", on)
template void std::_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, bool>, std::_Select1st<std::pair<EClothingSuitPart const, bool> >, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, bool> > >::clear(void);
