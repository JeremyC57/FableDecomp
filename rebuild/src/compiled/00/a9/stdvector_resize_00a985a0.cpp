// std::vector::resize(size_type new_size, const value_type& x) -- (vector<CCountedPointer<C3DGroup2> >) STLport two-argument resize with the range erase inline: shrink by copying the (empty) tail through the out-of-line __copy and destroying [new end, finish) through the out-of-line __destroy_aux, or grow through _M_fill_insert at the end
// Leaf: ?resize@?$vector@V?$CCountedPointer@VC3DGroup2@@@@V?$allocator@V?$CCountedPointer@VC3DGroup2@@@@@std@@@std@@QAEXIABV?$CCountedPointer@VC3DGroup2@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Port (B_FILLINSERT_1): the row-local namespace std vector / _Vector_base / allocator model is gone; stlport/fable_containers.h under
//   the opt-ins of the other _M_fill_insert caller 0x00A90D60 (GROUP_REMAP_PASS29 gives _M_fill_insert its Ego_r / FableWin protected
//   access, so this row now binds ?_M_fill_insert@...IAEX... = 0x00A97F70 instead of the public QAEX stand-in spelling), with
//   FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY (the existing declaration-only opt-in: retail calls it out of line). __copy and
//   __destroy_aux now come from the header bodies as pick-any COMDATs, comdat_cmp IDENTICAL to 0x00A90D60's copies.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A985A0, 88 bytes (+ int3 padding to 96), thiscall, `ret 8`.
// Identity (proven): std::vector<CCountedPointer<C3DGroup2> >::resize(size_type, const value_type&); evidence: its __destroy_aux callee 0x00A969D0 is catalog-bound as ??$__destroy_aux@PAV?$CCountedPointer@VC3DGroup2@@@@...; Ego_r.pdb / FableWin.pdb name the one-argument ?resize@?$vector@V?$CCountedPointer@VC3DGroup2@@@@... (the two-argument resize is this out-of-line COMDAT)
// Label: the manifest's "resize" is propagated (family J022: six resize bodies over 4/8-byte non-trivial elements;
//   retail has no identical-code folding, so each address is one element type).
// Callees: std::__copy<CCountedPointer<C3DGroup2>*, CCountedPointer<C3DGroup2>*, int> 0x00A95C00 (`__fastcall`: last / finish in ecx / edx, first, the
//   random_access_iterator_tag reference and `(int*)0` pushed), std::__destroy_aux<CCountedPointer<C3DGroup2>*> 0x00A969D0 (`__fastcall`,
//   the __false_type reference pushed), vector::_M_fill_insert(iterator, size_type, const value_type&) 0x00A97F70 (thiscall).
// Body: STLport 4.6 `if (__new_size < size()) erase(begin() + __new_size, end()); else insert(end(), __new_size - size(), __x);`
//   with erase = `pointer __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss()); _Destroy(__i, _M_finish);
//   _M_finish = __i;` and insert(pos, n, x) = _M_fill_insert(pos, n, x); the empty tags are homed in the dead size slot.
// Element: CCountedPointer<C3DGroup2>, CDeviceIndependent::Groups' element (Ego_r.pdb).
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class C3DGroup2;

template void std::vector<CCountedPointer<C3DGroup2> >::resize(std::vector<CCountedPointer<C3DGroup2> >::size_type, const CCountedPointer<C3DGroup2>&);
