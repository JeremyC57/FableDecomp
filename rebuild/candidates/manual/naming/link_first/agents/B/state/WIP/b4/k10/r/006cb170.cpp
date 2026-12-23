// std::__uninitialized_fill_n(CEngineTextureMorph* first, unsigned int n, const CEngineTextureMorph& x, const __false_type&) -- STLport fill of n raw texture morph records with copies of x; returns the end
// Leaf: ??$__uninitialized_fill_n@PAVCEngineTextureMorph@@IV1@@std@@YIPAVCEngineTextureMorph@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CB170, length 135 bytes (+ int3 padding), `__fastcall` (first in ecx,
// n in edx, x and the empty tag reference on the stack), `ret 8`. Single caller: vector<CEngineTextureMorph>::
// _M_insert_overflow 0x006CB390 (the `fill_len != 1` arm). The manifest label "Std_UninitCopyArray" is descriptive.
// Callees: malloc @ 0x00BFEA0E (the inline allocator), __uninitialized_copy(const CCompositeBlendDesc* first, last,
// result, const __false_type&) @ 0x005BAF28 (`__fastcall`; the vector copy constructor's const_pointer instantiation,
// distinct from the pointer one at 0x006CAC20).
// Layout: CEngineTextureMorph (Ego_r.pdb: OriginalTextureIndex +0, MorphID +4, vector<CCompositeBlendDesc> Blends +8;
// 20 bytes in retail); STLport vector {_M_start, _M_finish, _M_end_of_storage}.
// Shape: STLport 4.x verbatim, `for (; n > 0; --n, ++cur) _Construct(&*cur, x);` from a /Gr TU: the placement new
// null-tests the slot, the implicit record copy is two dwords and the inline STLport vector copy constructor
// (_Vector_base(n, a) zeroes the three words, allocates, sets start/finish/end, then __uninitialized_copy of the
// blends); the count lives in the `push ecx` frame word and the inner tag is homed over the dead `x` argument slot.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_ENGINE_MORPH_GROWTH_PASS33
#include "engine/CEngineTextureMorph.h"
template CEngineTextureMorph* __fastcall std::__uninitialized_fill_n<CEngineTextureMorph*, unsigned int, CEngineTextureMorph>(CEngineTextureMorph*, unsigned int, const CEngineTextureMorph&, const std::__false_type&);
