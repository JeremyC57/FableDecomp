// class C3DVector * __fastcall std::__uninitialized_copy<class C3DVector>(class C3DVector const *, class C3DVector const *, class C3DVector *, struct std::__false_type const &)
// Leaf: ??$__uninitialized_copy@VC3DVector@@@std@@YIPAVC3DVector@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006EFDB0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x0075B8D0 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?UninitCopy_006efdb0@@YIPAUSElement@@PBU1@0PAU1@UCRetailAllocator@@@Z.
// Model: the caller 0x0075B8D0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* block);
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
#include "engine/C3DVector.h"
namespace std {
struct __false_type { __false_type() {} };
struct random_access_iterator_tag { random_access_iterator_tag() {} };
template<class T1, class T2> inline void _Construct(T1* p, const T2& value) { new (p) T1(value); }
template<class T> class allocator {
public:
    allocator() {}
    T* allocate(unsigned int n) { return n != 0 ? (T*)malloc(n * sizeof(T)) : 0; }
    void deallocate(T* p, unsigned int) { if (p) free(p); }
};
#pragma auto_inline(off)
template <class _RandomAccessIter, class _OutputIter, class _Distance>
__declspec(noinline) _OutputIter __fastcall __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result,
                                                   const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
template <class T> __declspec(noinline) T* __fastcall __uninitialized_copy(const T* first, const T* last, T* result, const __false_type&)
{
    for (; first != last; ++first, ++result)
        _Construct(result, *first);
    return result;
}
#pragma auto_inline(on)
template <class _Tp>
inline _Tp* __copy_ptrs(const _Tp* __first, const _Tp* __last, _Tp* __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template<class T> class vector {
public:
    T* _M_start;                                 
    T* _M_finish;                                
    T* _M_end_of_storage;                        
    allocator<T> _M_alloc() const { return allocator<T>(); }
    unsigned int size() const { return (unsigned int)(_M_finish - _M_start); }
    unsigned int capacity() const { return (unsigned int)(_M_end_of_storage - _M_start); }
#pragma auto_inline(off)
     
    template<class ForwardIter>
    __declspec(noinline) T* _M_allocate_and_copy(unsigned int n, ForwardIter first, ForwardIter last)
    {
        T* result = _M_alloc().allocate(n);
        __uninitialized_copy(first, last, result, __false_type());
        return result;
    }
#pragma auto_inline(on)
    void _M_clear()
    {
        _M_alloc().deallocate(_M_start, capacity());
    }
    vector& operator=(const vector& x);
};
template<class T>
vector<T>& vector<T>::operator=(const vector<T>& __x)
{
    if (&__x != this) {
        const unsigned int __xlen = __x.size();
        if (__xlen > capacity()) {
            T* __tmp = _M_allocate_and_copy(__xlen, (const T*)__x._M_start + 0, (const T*)__x._M_finish + 0);
            _M_clear();
            this->_M_start = __tmp;
            this->_M_end_of_storage = this->_M_start + __xlen;
        }
        else if (size() >= __xlen) {
            __copy_ptrs((const T*)__x._M_start + 0, (const T*)__x._M_finish + 0, (T*)this->_M_start, __false_type());
        }
        else {
            __copy_ptrs((const T*)__x._M_start, (const T*)__x._M_start + size(), (T*)this->_M_start, __false_type());
            __uninitialized_copy((const T*)__x._M_start + size(), (const T*)__x._M_finish + 0, this->_M_finish, __false_type());
        }
        this->_M_finish = this->_M_start + __xlen;
    }
    return *this;
}
}
template C3DVector * __fastcall std::__uninitialized_copy<C3DVector>(C3DVector const *, C3DVector const *, C3DVector *, std::__false_type const &);
