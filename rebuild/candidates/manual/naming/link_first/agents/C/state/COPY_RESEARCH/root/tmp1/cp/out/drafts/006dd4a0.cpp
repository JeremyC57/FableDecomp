// std::vector::resize(unsigned int new_size) -- STLport vector<CAttackHistoryCombo>::resize(n): erase the surplus [begin + n, end) when shrinking, else fill-insert n - size() default attack-history combos at the end
// Leaf: ?resize@?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DD4A0, 91 bytes, thiscall on the vector, `ret 4`.
// Identity: FableWin.pdb ?resize@?$vector@VCAttackHistoryCombo@@...@@QAEXI@Z; sole caller
//   GFSerialiseVectorBinaryIn<CAttackHistoryCombo> 0x006DD580 (landed; the catalog's "<CBrainUpdateZone>" is propagated).
// Callees: vector<CAttackHistoryCombo>::erase(first, last) 0x006DC9F0, vector<CAttackHistoryCombo>::_M_fill_insert(pos,
//   n, const T&) 0x006DCCC0 (the inline insert's body).
// Layout: Ego_r.pdb CAttackHistoryCombo: AttackCombo vector<pair<EAttackHistoryType, EDamageAttribute> > +0 (12 bytes in
//   retail STLport), Multiplier float +0xC (retail 16 bytes); FableWin.pdb lists its user default constructor.
//   The leaf names the exact one-argument symbol (the inline two-argument resize is also emitted as a COMDAT).
// Shape: STLport 4.x `void resize(size_type n) { resize(n, _Tp()); }` with the two-argument
//   `resize(n, const _Tp& x) { if (n < size()) erase(begin() + n, end()); else insert(end(), n - size(), x); }` inline:
//   CAttackHistoryCombo's default constructor zeroes only the combo vector's three words (Multiplier is left
//   unset), stored after the 16-byte size subtraction (`sar edi,4`; the erase address `shl eax,4 ; add eax,edx`).
//   The temporary's vector destructor (`if (_M_start) free(_M_start)`) folds away as in retail because erase and
//   _M_fill_insert are in sight (noinline, the text of their rows) and never write through the value reference (the retail TU
//   holds their bodies); declaration-only callees make VC7.1 re-test the start word after the call (112 v 91 bytes).
// Inline-budget: noinline / auto_inline(off) on erase, _M_fill_insert, _M_insert_overflow and the six range helpers -- retail calls each (0x006DC9F0,
//   0x006DCCC0, 0x006DCA50, 0x006DBCE0, 0x006DBD20, 0x006DBD50, 0x006DBDC0, 0x006DC670, 0x006DBD90).
// Inline-budget: FABLE_FORCEINLINE on _Construct and __uninitialized_copy_pairs (descriptive name of STLport's __uninitialized_copy where 0x004F9408
//   expands it) -- as plain inline bodies the size-mode copy constructor calls them and its copy differs from 0x004F9408.
// Label correction: catalogued as `vector<std::pair<CCharString...>::resize` (propagated); the element is
//   CAttackHistoryCombo.
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size);         // 0x00BFEA0E (allocator, not emitted here)
extern "C" void __cdecl free(void* block);                  // 0x00BFEA14
inline void* operator new(unsigned int, void* p) { return p; }

enum EAttackHistoryType { ATTACK_HISTORY_TYPE_0 };
enum EDamageAttribute { DAMAGE_ATTRIBUTE_0 };

namespace std {

struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };

template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator>
inline void __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&)
{
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
template <class _ForwardIterator> inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    __destroy_aux(__first, __last, __false_type());
}

template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
    pair() : first(_T1()), second(_T2()) { }
    pair(const pair& __o) : first(__o.first), second(__o.second) { }
};

template <class _Tp> class allocator {
public:
    allocator() { }
    allocator(const allocator&) { }
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};

template <class _Value, class _Alloc> class _STLP_alloc_proxy : public _Alloc {
public:
    _Value _M_data;
};

template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;                                          // +0x00
    _Tp* _M_finish;                                         // +0x04
    _STLP_alloc_proxy<_Tp*, _Alloc> _M_end_of_storage;      // +0x08
    _Vector_base(unsigned int __n, const _Alloc& __a);      // 0x004F9450 for the attack-combo pairs
    _Vector_base() : _M_start(0), _M_finish(0) { _M_end_of_storage._M_data = 0; }
    ~_Vector_base() { _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start); }
};

template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    typedef _Tp* pointer;
    typedef _Tp* iterator;
    typedef unsigned int size_type;
    typedef __false_type _TrivialAss;
    typedef __false_type _IsPODType;
    vector() { }
    vector(const vector<_Tp, _Alloc>& __x);                 // 0x004F9408 for the attack-combo pairs (landed)
    ~vector() { _Destroy(this->_M_start, this->_M_finish); }
    vector<_Tp, _Alloc>& operator=(const vector<_Tp, _Alloc>& __x);   // 0x004F9508 for the attack-combo pairs (called by fill, __copy_backward)
    _Alloc get_allocator() const { return _Alloc(); }
    protected:
    void _M_clear();                                        // 0x004F963D for CAttackHistoryCombo
    void _M_set(pointer __s, pointer __f, pointer __e)
    {
        this->_M_start = __s;
        this->_M_finish = __f;
        this->_M_end_of_storage._M_data = __e;
    }
    void _M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len,
                            bool __atend = false);         // 0x006DCA50 for CAttackHistoryCombo (landed)
    public:
    void _M_fill_insert(pointer __position, size_type __n, const _Tp& __x);    // 0x006DCCC0
    iterator begin() { return this->_M_start; }
    iterator end() { return this->_M_finish; }
    size_type size() const { return size_type(this->_M_finish - this->_M_start); }
    iterator erase(iterator __first, iterator __last);                         // 0x006DC9F0
    void insert(iterator __pos, size_type __n, const _Tp& __x) { _M_fill_insert(__pos, __n, __x); }
    void resize(size_type __new_size, const _Tp& __x)
    {
        if (__new_size < size())
            erase(begin() + __new_size, end());
        else
            insert(end(), __new_size - size(), __x);
    }
    void resize(size_type __new_size) { resize(__new_size, _Tp()); }
};

} // namespace std

#ifdef _MSC_VER
#pragma optimize("s", on)                                   // ??_G 0x004E1CFC is size code
#endif
class CAttackHistoryCombo {                                 // 16 bytes in retail
public:
    std::vector<std::pair<EAttackHistoryType, EDamageAttribute> > AttackCombo;   // +0x00
    float Multiplier;                                                            // +0x0C
    CAttackHistoryCombo() { }
};
// With this instance in the size part the unit writes the size-code ??_G 0x004E1CFC (else a speed copy, 40 bytes).
namespace std { template <> inline void _Destroy<CAttackHistoryCombo>(CAttackHistoryCombo* __pointer) { __pointer->~CAttackHistoryCombo(); } }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

namespace std {

template <class _T1, class _T2> FABLE_FORCEINLINE void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }

template <class _Tp> inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }

// The copy constructor of the attack-combo pairs, 0x004F9408 (size code): in sight, so that VC7.1 knows it only reads its argument.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template <class _InputIter, class _ForwardIter>             // STLport's __uninitialized_copy, expanded there in retail
FABLE_FORCEINLINE _ForwardIter __uninitialized_copy_pairs(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&)
{
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template <>
inline vector<pair<EAttackHistoryType, EDamageAttribute> >::vector(const vector<pair<EAttackHistoryType, EDamageAttribute> >& __x)
    : _Vector_base<pair<EAttackHistoryType, EDamageAttribute>, allocator<pair<EAttackHistoryType, EDamageAttribute> > >(__x.size(), __x.get_allocator())
{
    this->_M_finish = __uninitialized_copy_pairs(__x._M_start, __x._M_finish, this->_M_start, __false_type());
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

// The helpers with the text of their rows, kept out of line.
#pragma auto_inline(off)
template <class _InputIter, class _ForwardIter>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last,
                                                                  _ForwardIter __result, const __false_type&)
{                                                                                  // 0x006DBCE0
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
__declspec(noinline) _BidirectionalIter __fastcall __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last,
                                                                   _BidirectionalIter __result,
                                                                   const random_access_iterator_tag&, _Distance*)
{                                                                                  // 0x006DBDC0
    for (_Distance __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
template <class _ForwardIter, class _Tp>
__declspec(noinline) void __fastcall fill(_ForwardIter __first, _ForwardIter __last, const _Tp& __val)
{                                                                                  // 0x006DBD20
    for (; __first != __last; ++__first)
        *__first = __val;
}
template <class _ForwardIter, class _Size, class _Tp>
__declspec(noinline) _ForwardIter __fastcall uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x)
{                                                                                  // 0x006DC670
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
template <class _RandomAccessIter, class _OutputIter, class _Distance>
__declspec(noinline) _OutputIter __fastcall __copy(_RandomAccessIter __first, _RandomAccessIter __last,
                                                   _OutputIter __result, const random_access_iterator_tag&, _Distance*)
{                                                                                  // 0x006DBD50
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
#pragma auto_inline(on)

template <class _Tp>
inline _Tp* __copy_ptrs(_Tp* __first, _Tp* __last, _Tp* __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}

template <class _Tp>
inline _Tp* __copy_backward_ptrs(_Tp* __first, _Tp* __last, _Tp* __result, const __false_type&)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}

#pragma auto_inline(off)
template <class _ForwardIter, class _Size, class _Tp>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&)
{                                                                                  // 0x006DBD90
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::_M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len, bool __atend)
{
    const size_type __old_size = size();
    const size_type __len = __old_size + (max)(__old_size, __fill_len);

    pointer __new_start = this->_M_end_of_storage.allocate(__len);
    pointer __new_finish = __new_start;
    __new_finish = __uninitialized_copy(this->_M_start, __position, __new_start, __false_type());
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
template <class _Tp, class _Alloc>
_Tp* vector<_Tp, _Alloc>::erase(_Tp* __first, _Tp* __last)
{
    pointer __i = __copy_ptrs(__last, this->_M_finish, __first, _TrivialAss());
    _Destroy(__i, this->_M_finish);
    this->_M_finish = __i;
    return __first;
}
template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::_M_fill_insert(pointer __position, size_type __n, const _Tp& __x)
{
    if (__n != 0) {
        if (size_type(this->_M_end_of_storage._M_data - this->_M_finish) >= __n) {
            _Tp __x_copy = __x;
            const size_type __elems_after = this->_M_finish - __position;
            pointer __old_finish = this->_M_finish;
            if (__elems_after > __n) {
                __uninitialized_copy(this->_M_finish - __n, this->_M_finish, this->_M_finish, _IsPODType());
                this->_M_finish += __n;
                __copy_backward_ptrs(__position, __old_finish - __n, __old_finish, _TrivialAss());
                fill(__position, __position + __n, __x_copy);
            } else {
                uninitialized_fill_n(this->_M_finish, __n - __elems_after, __x_copy);
                this->_M_finish += __n - __elems_after;
                __uninitialized_copy(__position, __old_finish, this->_M_finish, _IsPODType());
                this->_M_finish += __elems_after;
                fill(__position, __old_finish, __x_copy);
            }
        } else
            _M_insert_overflow(__position, __x, _IsPODType(), __n);
    }
}
#pragma auto_inline(on)

template void vector<CAttackHistoryCombo>::resize(unsigned int);

} // namespace std