// std::__uninitialized_copy(const C3DVector* first, const C3DVector* last, C3DVector* result, const __false_type&) -- STLport 4.6 _uninitialized.h: copy-construct [first, last) at result
// Leaf: ??$__uninitialized_copy@PBVC3DVector@@PAV1@@std@@YIPAVC3DVector@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006EFDB0, 50 bytes, `__fastcall`, `ret 8`.
// Identity: the caller is vector<C3DVector>::operator= 0x0075B8D0 (Ego_r.pdb and FableWin.pdb), whose copy is equal; no PDB name set lists the instance.
//   Model: the caller's own declarations and one explicit instantiation.
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
#include "engine/C3DVector.h"
namespace std {
struct __false_type { __false_type() {} };
template<class T1, class T2> inline void _Construct(T1* p, const T2& value) { new (p) T1(value); }
template <class InputIter, class ForwardIter> __declspec(noinline) ForwardIter __fastcall __uninitialized_copy(InputIter first, InputIter last, ForwardIter result, const __false_type&)
{
    for (; first != last; ++first, ++result)
        _Construct(&*result, *first);
    return result;
}
}

template C3DVector * __fastcall std::__uninitialized_copy<C3DVector const *, C3DVector *>(C3DVector const *, C3DVector const *, C3DVector *, std::__false_type const &);
