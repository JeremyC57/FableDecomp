// std::list<CCountedPointer<CCompositeSurfaceCache>, std::allocator<..> >::~list() -- the inline ~_List_base: clears the nodes (0x00B2EA90, out of line), then frees the sentinel node
// Leaf: ??1?$list@V?$CCountedPointer@VCCompositeSurfaceCache@@@@V?$allocator@V?$CCountedPointer@VCCompositeSurfaceCache@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2EC50, 25 bytes.
// The body is stl/_list.h; the unit of clear() 0x00B2EA90 writes this copy and is included here.
#include "../src/compiled/00/b2/stdListbaseCCountedPointerCCompositeSurfaceCachestdallocatorCCountedPointerCComp_clear_00b2ea90.cpp"
