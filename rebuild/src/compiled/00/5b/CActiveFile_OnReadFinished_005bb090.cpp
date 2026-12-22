// std::_Rb_tree<EClothingSuitPart, pair<EClothingSuitPart const, bool> >::~_Rb_tree() -- STLport 4.6 (stlport/fable_map.h), explicit instantiation
// Leaf: ??1?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BB090, 23 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_RBTREE_1; best evidence, one source): the retail caller(s) 0x005B76D1 (CTCInventoryClothing::ConstructScreen); 0x005B8743 (CTCInventoryClothing::ConstructScreenPC) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?OnReadFinished_4@@YIXPAUCActiveFile@@@Z.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/EClothingSuitPart.h"
#pragma optimize("s", on)

template std::_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, bool>, std::_Select1st<std::pair<EClothingSuitPart const, bool> >, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, bool> > >::~_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, bool>, std::_Select1st<std::pair<EClothingSuitPart const, bool> >, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, bool> > >(void);
