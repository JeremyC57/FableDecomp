// PKCTRRedblackTree::`scalar deleting destructor'(unsigned int flags) -- slot 14 of the tree vtable 0x012B2F0C: the out-of-line destructor
//   0x00C19250, then operator delete when bit 0 of flags is set.
// Leaf: ??_GPKCTRRedblackTree@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19660; calls 0x00C19250 at 0x00C19663.
// Port (NFB16 pkctr, 2026-12-08): was the free stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z
//   calling an unbound free stand-in for 0x00C19250. The compiler-generated `??_G` of libpk/PKCTRRedblackTree.h, emitted with the vtable by the
//   destructor's translation unit (0x00C19250), included below with no code of its own; compiled /EHsc like that TU (CATALOG_CHANGES) so its
//   pick-any copy of the destructor keeps the retail EH frame.
#include "../src/compiled/00/c1/unattributed_CListNode00c19250dtor_00c19250.cpp"
