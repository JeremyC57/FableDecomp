// std::vector<C3DVertex2>::_M_fill_insert(iterator pos, size_type n, const value_type& x) -- STLport fill insert of n copies of one 32-byte mesh vertex: in place through a local copy of x when the spare capacity holds n (shift the tail, then fill), else hand over to _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@IAEXPAVC3DVertex2@@IABV3@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A97040, 307 bytes, thiscall `ret 0Ch`.
// Identity (probable): the landed C3DMeshFileVerticesChunk::ReadFromFile 0x00ABD150 sizes its CArray<C3DVertex2> vertex
//   array through it (bound there as an invented CArray<C3DVertex2>::Insert); the 32-byte element matches Ego_r.pdb
//   C3DVertex2 {C3DVector Position, Normal; float U, V}. Its overflow path is _M_insert_overflow 0x00A96B30.
// Callees: __uninitialized_copy 0x00A95A10, __copy_backward_ptrs 0x00A95A70, fill 0x00A94600, __uninitialized_fill_n
//   0x00A94950 (all __fastcall, landed), _M_insert_overflow 0x00A96B30.
// Body (B port): the STLport 4.6 _vector.c template of the shared stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR, _M_insert_overflow declaration only)
//   over engine/C3DVertex2.h; the helpers stay out-of-line __fastcall COMDATs through existing opt-ins (THEME_FILL_HELPERS_PASS30 __copy_backward_ptrs,
//   FILL_NOINLINE, FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N). Each pick-any COMDAT comdat_cmp IDENTICAL to its home rows. Replaces the row-local models.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE      // _M_fill_insert is a protected member
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVertex2.h"
template void std::vector<C3DVertex2>::_M_fill_insert(C3DVertex2*, unsigned int, const C3DVertex2&);
