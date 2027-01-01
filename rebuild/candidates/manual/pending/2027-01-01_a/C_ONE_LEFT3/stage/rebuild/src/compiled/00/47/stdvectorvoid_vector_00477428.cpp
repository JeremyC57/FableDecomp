// std::vector<float>::vector(const vector& x) -- STLport copy constructor: a base for x.size() elements, then the elements
// Leaf: ??0?$vector@MV?$allocator@M@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00477428, 56 bytes, `ret 4`, size code.
// Name: the callers copy vector<float> members: CEngineLocalDetailLayerDef::SpacingFromLayer 0x0047740C and COpinionSet::OpinionValues (Ego_r.pdb: CArray<float>).
// Calls: _Vector_base<float>::_Vector_base 0x00450E3A, std::__uninitialized_copy<const float*, float*> 0x0045EFE5.
// Form: the copy goes through the three-argument uninitialized_copy, which makes the tag; with a direct call of __uninitialized_copy the tag's
// address is pushed before _M_start is read. Both empty temporaries (allocator and tag) lie in the high byte of the argument's place.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

namespace std {

struct __true_type { __true_type() { } };

template <class _Tp> class allocator {
public:
    allocator() { }
    allocator(const allocator&) { }
};

template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __true_type&);   // 0x0045EFE5
template <class _InputIter, class _ForwardIter>
FABLE_FORCEINLINE _ForwardIter uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result)
{
    return __uninitialized_copy(__first, __last, __result, __true_type());
}

template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    _Vector_base(unsigned int __n, const _Alloc& __a);                                      // 0x00450E3A
};

template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    typedef _Vector_base<_Tp, _Alloc> _Base;
    typedef const _Tp* const_pointer;
    unsigned int size() const { return (unsigned int)(this->_M_finish - this->_M_start); }
    _Alloc get_allocator() const { return _Alloc(); }
    vector(const vector& __x);
};

template <class _Tp, class _Alloc>
vector<_Tp, _Alloc>::vector(const vector<_Tp, _Alloc>& __x)
    : _Vector_base<_Tp, _Alloc>(__x.size(), __x.get_allocator())
{
    this->_M_finish = uninitialized_copy((const_pointer)__x._M_start, (const_pointer)__x._M_finish,
                                         this->_M_start);
}

template class vector<float>;

}