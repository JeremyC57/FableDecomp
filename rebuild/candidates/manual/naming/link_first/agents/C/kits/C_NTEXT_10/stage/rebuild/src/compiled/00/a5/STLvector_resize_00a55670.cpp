// std::vector::resize(unsigned int new_size, const C3DAnimationSequenceData::C3DVectorWord& x) -- STLport resize of a quantised-position vector: erase the tail past new_size, or fill-insert copies of x at the end
// Leaf: ?resize@?$vector@VC3DVectorWord@C3DAnimationSequenceData@@V?$allocator@VC3DVectorWord@C3DAnimationSequenceData@@@std@@@std@@QAEXIABVC3DVectorWord@C3DAnimationSequenceData@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A55670, 85 bytes (+ int3 padding), `__fastcall` (this -> esi, start -> edi), `ret 8`.
// Identity: element is Ego_r.pdb C3DAnimationSequenceData::C3DVectorWord (short X, Y, Z; 6 bytes; the PDB name sets hold
//   vector<C3DAnimationSequenceData::C3DVectorWord>); the erase copy goes to the landed 6-byte __copy 0x00A52120 (catalog
//   "_Copy_impl<C3DAnimationSequenceData::C3DVectorWord*,...>"); the one caller 0x00A557CD is the resize(n) wrapper
//   0x00A557C0. The catalog's "vector<CBrainBehaviour>::resize" is propagated (CBrainBehaviour is 12 bytes).
// Callees: STLport __copy<C3DVectorWord*, C3DVectorWord*, int>(first, last, result, const random_access_iterator_tag&,
//   int*) 0x00A52120 (`__fastcall`: first ecx, last edx; the empty tag by reference into the dead new_size slot),
//   vector::_M_fill_insert(pos, n, x) 0x00A552B0 (catalog "Vector_InsertN_Triangle2").
// Shape: STLport 4.6 `if (__new_size < size()) erase(begin() + __new_size, end()); else insert(end(), __new_size -
//   size(), __x);` -- erase is `__i = __copy_ptrs(__last, _M_finish, __first, __false_type()); _Destroy(__i, _M_finish);
//   _M_finish = __i;` (the destroy loop of the trivially destructible record compiles away); size() is the 0x2AAAAAAB
//   reciprocal divide by 6. Byte twin of 0x00A97A50 (vector<C3DTriangle2>, other callees).
#define FABLE_RETAIL_C3DANIMATIONSEQUENCEDATA_READ
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationSequenceData.h"

template void std::vector<C3DAnimationSequenceData::C3DVectorWord>::resize(unsigned int, const C3DAnimationSequenceData::C3DVectorWord&);
