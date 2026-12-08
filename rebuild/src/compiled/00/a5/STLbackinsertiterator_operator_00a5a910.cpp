// std::back_insert_iterator::operator=(const C2DVector& value) -- push the 2D vector onto the back of the target vector<C2DVector> (in place when there is capacity, else through _M_insert_overflow) and return the inserter
// Leaf: ??4?$back_insert_iterator@V?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@@std@@QAEAAV01@ABVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5A910, 69 bytes, `ret 4` (thiscall: the inserter in ecx).
// Callees: vector<C2DVector>::_M_insert_overflow(pointer, const value_type&, const __false_type&, size_type, bool) @ 0x004416E0 (the
//   owner row's spelling: protected, and C2DVector under FABLE_RETAIL_C2DVECTOR has a user copy constructor, so STLport's _IsPODType is
//   __false_type). Out-of-line COMDAT of the inline inserter used by the transform at 0x00A5A9D0 (the plane-projection of a C3DVector
//   range into a vector<C2DVector>).
// Label: the manifest's `Vector_Pair_Append` is descriptive; the body is STLport 4.6's
//   `back_insert_iterator<vector<C2DVector> >::operator=`.
// Port (NFB13, acctB_b12b17): was a local vector model binding the stand-in public `__true_type` spelling of 0x004416E0; now the
//   shared STLport header with the 0x00A5A9D0 TU's opt-ins (B's row emits this same copy, EQ). The emitted operator= is this row's
//   explicit instantiation of the member.
// Shape: `container->push_back(value); return *this;` with push_back inline: `_M_finish != _M_end_of_storage` ->
//   placement-new null test + two dword copies + `add [ecx+4],8`; else `_M_insert_overflow(_M_finish, x, _IsPODType(), 1, true)`.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"

template std::back_insert_iterator<std::vector<C2DVector> >& std::back_insert_iterator<std::vector<C2DVector> >::operator=(const C2DVector&);
