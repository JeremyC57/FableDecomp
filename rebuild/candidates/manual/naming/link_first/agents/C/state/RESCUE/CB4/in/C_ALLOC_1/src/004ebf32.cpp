// std::vector<CCardDef>::operator=(const vector<CCardDef>& x) -- STLport copy assignment of a 68-byte card def vector: reallocate-and-copy when x outgrows the capacity, else assign over the live elements and destroy the surplus or copy-construct the tail
// Leaf: ??4?$vector@VCCardDef@@V?$allocator@VCCardDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBF32, 234 bytes, `ret 4` (thiscall).
// Caller: CTavernGameCardBaseDef::operator= @ 0x004EBC16 (landed; CardPack at +0x78, after CardOrders through 0x004EBCA9).
// Label correction: the catalog's "CShoveHaPennyRegionDef_CopyAssign_0x44" is wrong; the element is CCardDef (retail 0x44:
//   the 0x3C CParentDefClassBase, CardName +0x3C, CardVal +0x40; vtable 0x01243A44 = CCardDef in rtti-vtables.tsv, stored by
//   the _Construct @ 0x004EC08A).
// Callees: _M_allocate_and_copy(n, first, last) @ 0x004EC10F (this chunk), _M_clear() @ 0x004EC01C (labelled
//   CActiveFile::OnReadFinished, propagated), __copy_ptrs(first, last, result, const __false_type&) @ 0x004EC03F,
//   __destroy_aux(first, last, const __false_type&) @ 0x004DA636, _Construct(T*, const T&) @ 0x004EC08A.
// Shape: the same STLport 4.x `vector::operator=` source as 0x004EBCA9 / 0x004E9AD3; the 0x44 stride (`imul ..,44h` instead
//   of the 72-byte `lea` pair) changes VC7.1's register choice (x._M_start spilled, xlen in a frame word, `sub esp,0Ch`)
//   with no source change. POD empty `_TrivialAss()` = `xor eax,eax ; stosb` into the dead x slot; the destroy tag is a
//   NAMED uninitialised local; _Destroy / __destroy / __uninitialized_copy are `__forceinline` (the size TU out-lines them).
//   Frame-pointer size TU: `#pragma optimize("y", off)` + `("s", on)`.
// Model: no engine header for CCardDef (Ego_r.pdb gives 72 bytes, retail 0x44); local polymorphic model.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
class CCardDef : public CParentDefClassBase {               // 0x44 bytes, vtable 0x01243A44
public:
    long CardName;                                          // +0x3C
    long CardVal;                                           // +0x40
};

namespace std {
struct __false_type { };
template <class T> struct __type_traits {
    typedef __false_type has_trivial_assignment_operator;
    typedef __false_type has_trivial_destructor;
    typedef __false_type is_POD_type;
};
template <class I, class O> O __fastcall __copy_ptrs(I first, I last, O result, const __false_type&);   // 0x004EC03F
template <class I> void __fastcall __destroy_aux(I first, I last, const __false_type&);                                // 0x004DA636
template <class T1, class T2> void __fastcall _Construct(T1* p, const T2& val);                                                         // 0x004EC08A
template <class T> FABLE_FORCEINLINE void __destroy(T* first, T* last, T*)
{
    typedef typename __type_traits<T>::has_trivial_destructor _Trivial_destructor;
    _Trivial_destructor tag;
    __destroy_aux(first, last, tag);
}
template <class T> FABLE_FORCEINLINE void _Destroy(T* first, T* last) { __destroy(first, last, (T*)0); }
template <class T> FABLE_FORCEINLINE T* __uninitialized_copy(const T* first, const T* last, T* result, const __false_type&)
{
    T* cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(cur, *first);
    return cur;
}
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
public:
    typedef typename __type_traits<T>::has_trivial_assignment_operator _TrivialAss;
    typedef typename __type_traits<T>::is_POD_type _IsPODType;
    T* _M_start;                                            // +0x00
    T* _M_finish;                                           // +0x04
    T* _M_end_of_storage;                                   // +0x08
    unsigned int size() const { return unsigned int(_M_finish - _M_start); }
    unsigned int capacity() const { return unsigned int(_M_end_of_storage - _M_start); }
protected:
    template <class I> T* _M_allocate_and_copy(unsigned int n, I first, I last);   // 0x004EC10F
    void _M_clear();                                        // 0x004EC01C
public:
    vector& operator=(const vector& x);
};
template <class T, class A>
vector<T, A>& vector<T, A>::operator=(const vector<T, A>& x)
{
    if (&x != this) {
        const unsigned int xlen = x.size();
        if (xlen > capacity()) {
            T* tmp = _M_allocate_and_copy(xlen, (const T*)x._M_start + 0, (const T*)x._M_finish + 0);
            _M_clear();
            _M_start = tmp;
            _M_end_of_storage = _M_start + xlen;
        }
        else if (size() >= xlen) {
            T* i = __copy_ptrs((const T*)x._M_start + 0, (const T*)x._M_finish + 0, (T*)_M_start, _TrivialAss());
            _Destroy(i, _M_finish);
        }
        else {
            __copy_ptrs((const T*)x._M_start, (const T*)x._M_start + size(), (T*)_M_start, _TrivialAss());
            __uninitialized_copy((const T*)x._M_start + size(), (const T*)x._M_finish + 0, _M_finish, _IsPODType());
        }
        _M_finish = _M_start + xlen;
    }
    return *this;
}
template class vector<CCardDef>;
}
