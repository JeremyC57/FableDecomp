// std::vector::operator=(const vector<CArray<CRandomAppearanceMorph::CBodyPartMesh> >& x) -- STLport copy assignment of the body-part mesh tables: reallocate and copy when x outgrows the capacity, else assign over the live prefix and destroy or copy-construct the rest
// Leaf: ??4?$vector@V?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@V?$allocator@V?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00675980, 312 bytes (310 without padding), thiscall `ret 4`, returns `*this`.
//   Caller: CRandomAppearanceMorph::operator= 0x00675B60 (landed; BodyParts +0x00, a CArray<CArray<CBodyPartMesh> >).
// Callees (out of line in this TU): vector::_M_allocate_and_copy(n, first, last) 0x006758B0 (thiscall),
//   __destroy_aux(first, last, const __false_type&) 0x00675850 (`__fastcall`; _M_clear's and the shrink path's _Destroy),
//   free 0x00BFEA14 (deallocate), __copy(.., const random_access_iterator_tag&, int*) 0x00675790 (behind
//   __copy_ptrs(.., __false_type)), __uninitialized_copy(.., const __false_type&) 0x00675820.
// Label correction: the catalog "Vector_Assign_12byte_StringPair" -- the 12-byte element is a CArray (retail STLport
//   vector) of CRandomAppearanceMorph::CBodyPartMesh, not a string pair.
// Shape: STLport 4.6 operator= verbatim; this TU keeps _M_allocate_and_copy out of line and inlines _M_clear (the
//   __destroy_aux call + the null-tested free); `__x._M_start + size()` is the signed divide by 12 rescaled with `lea`;
//   same-TU noinline helper bodies (auto_inline off) that never touch their tags let VC7.1 home x._M_finish and the
//   empty tags in x's dead argument slot and hoist the shared `push 0` above the size test, as retail.
extern "C" void* __cdecl malloc(unsigned int size);                                  // 0x00BFEA0E
extern "C" void __cdecl free(void* p);                                               // 0x00BFEA14
inline void* operator new(unsigned int, void* __p) throw() { return __p; }

class CRandomAppearanceMorph {
public:
    class CBodyPartMesh;
};

namespace std {
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };

template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }

#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
template <class _InputIter, class _ForwardIter>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&)
{                                                                                     // 0x00675820
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template <class _RandomAccessIter, class _OutputIter, class _Distance>
__declspec(noinline) _OutputIter __fastcall __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result, const random_access_iterator_tag&, _Distance*)
{                                                                                     // 0x00675790
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
template <class _ForwardIterator>
__declspec(noinline) void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&)
{                                                                                     // 0x00675850
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif

template <class _ForwardIterator> inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    __destroy_aux(__first, __last, __false_type());
}

template <class _InputIter, class _OutputIter>
inline _OutputIter __copy_ptrs(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}

template <class _Tp> class allocator {
public:
    allocator() { }
    _Tp* allocate(unsigned int __n, const void* = 0) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p) free(__p); }
};

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};

template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;
};

template <class _Tp, class _Alloc = allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
public:
    typedef unsigned int size_type;
    typedef _Tp* pointer;
    typedef const _Tp* const_pointer;
    typedef __false_type _TrivialAss;
    typedef __false_type _IsPODType;
    vector(const vector& __x);                                                       // 0x00675230
    size_type size() const { return size_type(this->_M_finish - this->_M_start); }
    size_type capacity() const { return size_type(this->_M_end_of_storage._M_data - this->_M_start); }
    protected:
    template <class _ForwardIter>
    pointer _M_allocate_and_copy(size_type __n, _ForwardIter __first, _ForwardIter __last);     // 0x006758B0
    public:
    protected:
    void _M_clear()
    {
        _Destroy(this->_M_start, this->_M_finish);
        this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    }
    public:
    vector& operator=(const vector& __x);
};

template <class _Tp, class _Alloc>
vector<_Tp, _Alloc>& vector<_Tp, _Alloc>::operator=(const vector<_Tp, _Alloc>& __x)
{
    if (&__x != this) {
        const size_type __xlen = __x.size();
        if (__xlen > capacity()) {
            pointer __tmp = _M_allocate_and_copy(__xlen, (const_pointer)__x._M_start + 0, (const_pointer)__x._M_finish + 0);
            _M_clear();
            this->_M_start = __tmp;
            this->_M_end_of_storage._M_data = this->_M_start + __xlen;
        }
        else if (size() >= __xlen) {
            pointer __i = __copy_ptrs((const_pointer)__x._M_start + 0, (const_pointer)__x._M_finish + 0, (pointer)this->_M_start, _TrivialAss());
            _Destroy(__i, this->_M_finish);
        }
        else {
            __copy_ptrs((const_pointer)__x._M_start, (const_pointer)__x._M_start + size(), (pointer)this->_M_start, _TrivialAss());
            __uninitialized_copy((const_pointer)__x._M_start + size(), (const_pointer)__x._M_finish + 0, this->_M_finish, _IsPODType());
        }
        this->_M_finish = this->_M_start + __xlen;
    }
    return *this;
}

template <> vector<CRandomAppearanceMorph::CBodyPartMesh>& vector<CRandomAppearanceMorph::CBodyPartMesh>::operator=(const vector<CRandomAppearanceMorph::CBodyPartMesh>&);   // out of line
}

template <class T> class CArray : public std::vector<T> {                           // retail CArray<T>: an STLport vector, without members of its own; its assignment is the vector's
public:
    ~CArray() { if (this->_M_start) free(this->_M_start); }
};

typedef CArray<CRandomAppearanceMorph::CBodyPartMesh> CBodyPartMeshArray;

namespace std {
extern template void __fastcall __destroy_aux<CBodyPartMeshArray*>(CBodyPartMeshArray*, CBodyPartMeshArray*, const __false_type&);   // 0x00675850, called
template vector<CBodyPartMeshArray>& vector<CBodyPartMeshArray>::operator=(const vector<CBodyPartMeshArray>&);
}
