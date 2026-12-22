// CArray<C2DLineF>::DeallocateUnusedMemory() -- shrink a C2DLineF array to fit: when it has spare capacity, copy the lines into an exactly reserved temporary, release the old storage and swap the temporary in (its destructor frees what it got)
// Leaf: ?DeallocateUnusedMemory@?$CArray@VC2DLineF@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A74EA0, 173 bytes, thiscall `ret`.
// Caller: 0x00A7416C (the CPhysicsMesh navigation-line TU). PDB name set: CArray<T> has DeallocateMemory and
//   DeallocateUnusedMemory (Ego_r.pdb); the catalog's "Vector_ShrinkToFit_C2DLineF" is descriptive.
// Callees: vector<C2DLineF>::reserve 0x00A74940 (this chunk, on the temporary), vector<C2DLineF>::_M_range_insert<C2DLineF*>(pos,
//   first, last, const forward_iterator_tag&) 0x00A74AC0 (STLport member-template insert of non-const begin()/end()), vector<C2DLineF>::erase(first, last) 0x00A748E0 (inside the
//   inline DeallocateMemory, landed 0x00A74C60), free 0x00BFEA14.
// Shape: `if (capacity() > size()) { CArray<T> temp; temp.reserve(size()); temp.insert(temp.begin(), begin(), end());
//   DeallocateMemory(); swap(temp); }` -- capacity/size from one start load (unsigned `jbe`), the temporary's inline
//   ctor zeroes its three words after the size push, the empty forward_iterator_tag at frame byte 3, DeallocateMemory
//   inline (erase + detach + free), then STLport vector::swap and the temporary's ~_Vector_base (deallocate = `if (p)
//   free(p)`) folded into "load the old start, take the temporary's three words, free the old start".
//   That folding (no stores back into the temporary, the old start loaded FIRST) needs the three callees as same-TU
//   noinline bodies: declaration-only, the temporary counts as captured and the hand-over spelling schedules the start
//   loads the other way (173 v 173), the swap spelling keeps dead stores. All three are STLport's bodies, equal to the
//   landed rows 0x00A74940, 0x00A74AC0 and 0x00A748E0.
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size);         // 0x00BFEA0E
extern "C" void __cdecl free(void* block);                  // 0x00BFEA14
inline void* operator new(unsigned int, void* p) { return p; }

#include "engine/C2DVector.h"
class C2DLineF {                                            // 16 bytes: two end points
public:
    C2DVector Start;                                        // +0x00
    C2DVector End;                                          // +0x08
};

namespace std {
struct forward_iterator_tag { forward_iterator_tag() { } };
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class _Tp> inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }

template <class _RandomAccessIter, class _OutputIter, class _Distance>
FABLE_FORCEINLINE _OutputIter __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result,
                                 const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
template <class _InputIter, class _OutputIter>
FABLE_FORCEINLINE _OutputIter __copy_ptrs(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
#pragma auto_inline(off)
template <class _InputIter, class _ForwardIter>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&)
{
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
__declspec(noinline) _BidirectionalIter __fastcall __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last,
                                              _BidirectionalIter __result, const random_access_iterator_tag&,
                                              _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
template <class _InputIter, class _OutputIter>
__declspec(noinline) _OutputIter __fastcall copy(_InputIter __first, _InputIter __last, _OutputIter __result)
{
    return __copy_ptrs(__first, __last, __result, __false_type());
}
#pragma auto_inline(on)
template <class _BidirectionalIter1, class _BidirectionalIter2>
inline _BidirectionalIter2 copy_backward(_BidirectionalIter1 __first, _BidirectionalIter1 __last, _BidirectionalIter2 __result)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}

template <class _Tp> inline void swap(_Tp& __a, _Tp& __b) { _Tp __tmp = __a; __a = __b; __b = __tmp; }

template <class _Tp> class allocator {
public:
    allocator() { }
    allocator(const allocator<_Tp>&) { }
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
    _STLP_alloc_proxy(const _MaybeReboundAlloc& __a, _Value __p) : _MaybeReboundAlloc(__a), _M_data(__p) { }
};

template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Vector_base(const _Alloc& __a) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, 0) { }
    ~_Vector_base() { _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start); }
    _Tp* _M_start;                                          // +0x00
    _Tp* _M_finish;                                         // +0x04
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage; // +0x08
};

template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    typedef unsigned int size_type;
    typedef _Tp* pointer;
    typedef _Tp* iterator;
    typedef const _Tp* const_iterator;
    typedef _Alloc allocator_type;
    explicit vector(const allocator_type& __a = allocator_type()) : _Vector_base<_Tp, _Alloc>(__a) { }
    iterator begin() { return this->_M_start; }
    iterator end() { return this->_M_finish; }
    size_type size() const { return size_type(this->_M_finish - this->_M_start); }
    size_type capacity() const { return size_type(this->_M_end_of_storage._M_data - this->_M_start); }
    pointer _M_allocate_and_copy(size_type __n, pointer __first, pointer __last)
    {
        pointer __result = this->_M_end_of_storage.allocate(__n);
        __uninitialized_copy(__first, __last, __result, __false_type());
        return __result;
    }
    void _M_clear()
    {
        this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    }
    void _M_set(pointer __s, pointer __f, pointer __e)
    {
        this->_M_start = __s;
        this->_M_finish = __f;
        this->_M_end_of_storage._M_data = __e;
    }
    void reserve(size_type __n);                                                                    // 0x00A74940
    template <class _ForwardIterator>
    void _M_range_insert(iterator __pos, _ForwardIterator __first, _ForwardIterator __last, const forward_iterator_tag&);   // 0x00A74AC0 <C2DLineF*>
    template <class _InputIterator>
    void insert(iterator __pos, _InputIterator __first, _InputIterator __last)
    {
        _M_range_insert(__pos, __first, __last, forward_iterator_tag());
    }
    iterator erase(iterator __first, iterator __last);                                              // 0x00A748E0
    void swap(vector<_Tp, _Alloc>& __x)
    {
        std::swap(this->_M_start, __x._M_start);
        std::swap(this->_M_finish, __x._M_finish);
        std::swap(this->_M_end_of_storage._M_data, __x._M_end_of_storage._M_data);
    }
};

#pragma auto_inline(off)
// 0x00A74940: reserve, STLport's body as in the landed row -- same-TU noinline.
template <class _Tp, class _Alloc>
__declspec(noinline) void vector<_Tp, _Alloc>::reserve(size_type __n)
{
    if (capacity() < __n) {
        const size_type __old_size = size();
        pointer __tmp;
        if (this->_M_start) {
            __tmp = _M_allocate_and_copy(__n, this->_M_start, this->_M_finish);
            _M_clear();
        }
        else {
            __tmp = this->_M_end_of_storage.allocate(__n);
        }
        _M_set(__tmp, __tmp + __old_size, __tmp + __n);
    }
}
// 0x00A74AC0: the forward range insert, STLport's body as in the landed row -- same-TU noinline.
template <class _Tp, class _Alloc> template <class _ForwardIterator>
__declspec(noinline) void vector<_Tp, _Alloc>::_M_range_insert(iterator __position, _ForwardIterator __first, _ForwardIterator __last, const forward_iterator_tag&)
{
    if (__first != __last) {
        size_type __n = __last - __first;
        if (size_type(this->_M_end_of_storage._M_data - this->_M_finish) >= __n) {
            const size_type __elems_after = this->_M_finish - __position;
            pointer __old_finish = this->_M_finish;
            if (__elems_after > __n) {
                __uninitialized_copy(this->_M_finish - __n, this->_M_finish, this->_M_finish, __false_type());
                this->_M_finish += __n;
                copy_backward(__position, __old_finish - __n, __old_finish);
                copy(__first, __last, __position);
            }
            else {
                _ForwardIterator __mid = __first;
                __mid += __elems_after;
                __uninitialized_copy(__mid, __last, this->_M_finish, __false_type());
                this->_M_finish += __n - __elems_after;
                __uninitialized_copy(__position, __old_finish, this->_M_finish, __false_type());
                this->_M_finish += __elems_after;
                copy(__first, __mid, __position);
            }
        }
        else {
            const size_type __old_size = size();
            const size_type __len = __old_size + (max)(__old_size, __n);
            pointer __new_start = this->_M_end_of_storage.allocate(__len);
            pointer __new_finish = __new_start;
            __new_finish = __uninitialized_copy(this->_M_start, __position, __new_start, __false_type());
            __new_finish = __uninitialized_copy(__first, __last, __new_finish, __false_type());
            __new_finish = __uninitialized_copy(__position, this->_M_finish, __new_finish, __false_type());
            _M_clear();
            _M_set(__new_start, __new_finish, __new_start + __len);
        }
    }
}
// 0x00A748E0: erase(first, last), STLport's body as in the landed row -- same-TU noinline.
template <class _Tp, class _Alloc>
__declspec(noinline) _Tp* vector<_Tp, _Alloc>::erase(iterator __first, iterator __last)
{
    pointer __i = __copy_ptrs(__last, this->_M_finish, __first, __false_type());
    this->_M_finish = __i;
    return __first;
}
#pragma auto_inline(on)
}

template <class T> class CArray : public std::vector<T> {
public:
    void DeallocateMemory()
    {
        if (this->capacity() > 0) {
            this->erase(this->begin(), this->end());
            T* p = this->_M_start;
            this->_M_start = 0;
            this->_M_finish = 0;
            this->_M_end_of_storage._M_data = 0;
            if (p)
                free(p);
        }
    }
    void DeallocateUnusedMemory();
};

template <class T> void CArray<T>::DeallocateUnusedMemory()
{
    if (this->capacity() > this->size()) {
        CArray<T> temp;
        temp.reserve(this->size());
        temp.insert(temp.begin(), this->begin(), this->end());
        DeallocateMemory();
        this->swap(temp);
    }
}

template class CArray<C2DLineF>;