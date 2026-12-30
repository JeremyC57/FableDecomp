// std::vector<EClothingSuitPart>::_M_insert_overflow(EClothingSuitPart* position, const EClothingSuitPart& x, const __false_type&, size_type fill_len, bool atend) -- STLport vector growth for a 4-byte enum: allocate old + max(old, fill_len) slots, copy the head, construct fill_len copies of x, copy the tail unless appending, free the old block and adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@W4EClothingSuitPart@@V?$allocator@W4EClothingSuitPart@@@std@@@std@@IAEXPAW4EClothingSuitPart@@ABW43@ABU__false_type@2@I_N@Z
// Retail: Fable.exe @ 0x005BB4E6, 180 bytes, `ret 14h` (thiscall; position, x, the __false_type reference, fill_len, atend).
// Only caller: the vector's push_back @ 0x005BBA94 (`_M_insert_overflow(_M_finish, x, __false_type(), 1, true)`).
// Callees: malloc @ 0x00BFEA0E, free @ 0x00BFEA14 (both `__cdecl`), STLport __uninitialized_copy(first, last, result,
// const __false_type&) @ 0x005BA146 (landed; `__fastcall`, called twice).
// Body: STLport 4.x _vector.c _M_insert_overflow (the __false_type overload):
//     old = size(); len = old + (max)(old, fill_len); new_start = allocate(len);
//     new_finish = __uninitialized_copy(_M_start, pos, new_start, __false_type());
//     if (fill_len == 1) { _Construct(new_finish, x); ++new_finish; }
//     else new_finish = __uninitialized_fill_n(new_finish, fill_len, x, __false_type());
//     if (!atend) new_finish = __uninitialized_copy(pos, _M_finish, new_finish, __false_type());
//     _M_clear(); _M_set(new_start, new_finish, new_start + len);
// Shape: frame-pointer size TU (`optimize("s", on)`, `leave`); `(max)` through references (`lea ecx,[ebp+14h] ;
// jb ; lea ecx,[ebp-4]`) so old size lives in the frame word that allocate's result then reuses (`and [ebp-4],0` for zero);
// the __false_type temporaries sit in the high byte of the atend slot (`lea eax,[ebp+1Bh]`); fill_n, _Construct, _M_clear
// (trivial _Destroy + `if (p) free(p)`) and _M_set are inline. Model follows the landed vector<CCategory> twin 0x005C2C65.
// Element: EClothingSuitPart (engine/EClothingSuitPart.h).
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
extern "C" void* __cdecl malloc(unsigned int size);       // 0x00BFEA0E
extern "C" void __cdecl free(void* p);                    // 0x00BFEA14
inline void* operator new(unsigned int, void* where) { return where; }
#include "engine/EClothingSuitPart.h"
namespace std {
struct __false_type { __false_type() { } };               // user ctor: the tag temporaries take no stores
template <class _Tp> FABLE_FORCEINLINE const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }
template <class _T1, class _T2> FABLE_FORCEINLINE void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
// The body of the callee (landed 0x005BA146), kept out of line as in retail: with only a declaration VC7.1 must assume the
// tag reference escapes and gives the first __false_type temporary its own frame byte (`lea eax,[ebp-1]`, 181 v 180); seeing
// the body it homes the temporary in the dead high byte of the atend slot like retail.
template <class _InputIter, class _ForwardIter>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result,
                                                                  const __false_type&)            // 0x005BA146
{
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template <class _ForwardIter, class _Size, class _Tp>
FABLE_FORCEINLINE _ForwardIter __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&)
{
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
template <class _Tp> class allocator {
public:
    FABLE_FORCEINLINE _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    FABLE_FORCEINLINE void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Value, class _Alloc> class _STLP_alloc_proxy : public _Alloc {
public:
    _Value _M_data;
};
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Alloc> _M_end_of_storage;
};
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    typedef _Tp* pointer;
    typedef unsigned int size_type;
    FABLE_FORCEINLINE size_type size() const { return size_type(this->_M_finish - this->_M_start); }
protected:
    FABLE_FORCEINLINE void _M_clear()
    {
        this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    }
    FABLE_FORCEINLINE void _M_set(pointer __s, pointer __f, pointer __e)
    {
        this->_M_start = __s;
        this->_M_finish = __f;
        this->_M_end_of_storage._M_data = __e;
    }
    void _M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len, bool __atend = false);
};
template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::_M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len, bool __atend)
{
    const size_type __old_size = size();
    const size_type __len = __old_size + (max)(__old_size, __fill_len);
    pointer __new_start = this->_M_end_of_storage.allocate(__len);
    pointer __new_finish = __uninitialized_copy(this->_M_start, __position, __new_start, __false_type());
    if (__fill_len == 1) {
        _Construct(__new_finish, __x);
        ++__new_finish;
    } else
        __new_finish = __uninitialized_fill_n(__new_finish, __fill_len, __x, __false_type());
    if (!__atend)
        __new_finish = __uninitialized_copy(__position, this->_M_finish, __new_finish, __false_type());
    _M_clear();
    _M_set(__new_start, __new_finish, __new_start + __len);
}
template void vector<EClothingSuitPart>::_M_insert_overflow(EClothingSuitPart*, const EClothingSuitPart&, const __false_type&, unsigned int, bool);
}
