// std::_Rb_tree<...>::clear() of the map<unsigned long, CCountedPointer<CVertexBufferWin32> > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00BCE4B0 on the root
//   (header->parent), then the header's left / parent / right reset (re-read per store) and the count zeroed
// Leaf: ?clear@?$_Rb_tree@KU?$pair@$$CBKV?$CCountedPointer@VCVertexBufferWin32@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CCountedPointer@VCVertexBufferWin32@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CCountedPointer@VCVertexBufferWin32@@@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCE510, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREECLEAR_1): the tree type is the proven callee's: 0x00BCE4B0 is STLport _M_erase of map<unsigned long, CCountedPointer<CVertexBufferWin32> > (CEnginePrimitiveManagerFlareSprites::FlareVertexBuffers, Ego_r.pdb; see that
//   row). This is the only out-of-line clear body over that callee in Fable.exe, so it is the tree's own clear (the landed precedent
//   0x004CFF70 / 0x004E7720 rule: one copy is _Rb_tree::clear; a second copy over the same tree is the container's inline clear, 0x006DC970).
//   Descriptive-by-library (STLport 4.6 spelling; the PDB name sets hold no STL instance names).
// Was the stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z (a __fastcall free function on a local model calling ?Detach_00bce4b0@CTCCarryable),
//   a group-1 collision with 37 other bodies of this shape.
#define FABLE_RETAIL_STLP_MAP
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CVertexBufferWin32;

template void std::_Rb_tree<unsigned long, std::pair<unsigned long const, CCountedPointer<CVertexBufferWin32> >, std::_Select1st<std::pair<unsigned long const, CCountedPointer<CVertexBufferWin32> > >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, CCountedPointer<CVertexBufferWin32> > > >::clear();
