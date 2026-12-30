// std::vector<CDefString>::vector(const vector<CDefString>& x) -- STLport vector copy constructor for a CArray<CDefString> (4-byte def-string handles): the base allocates exactly x.size() elements, then x's range is copy-constructed into them
// Leaf: ??0?$vector@VCDefString@@V?$allocator@VCDefString@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EC4B0, 66 bytes, `ret 4` (thiscall); the vector<C2DVector> twin 0x004EBE1A at a
//   4-byte stride.
// Callers: CObjectAugmentationParticleSet's copy constructor @ 0x004EC46D (StartPoint at +0x14, EndPoint at +0x20; Ego_r.pdb
//   CArray<CDefString> members, retail STLport vectors of 12 bytes), reached from the augmentation map's node creation 0x004EC43E.
// Form: as row 0x004EBE1A (the same template function), the types as in row 0x006DB450, shared headers.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27   // _Construct expanded in the copy loop
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
class CDefString { int _opaque; };
#pragma optimize("s", on)
template std::vector<CDefString, std::allocator<CDefString> >::vector(std::vector<CDefString, std::allocator<CDefString> > const &);
