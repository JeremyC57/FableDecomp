// struct std::pair<class CCharString, class C3DMeshVolume> * __fastcall std::__uninitialized_fill_n<struct std::pair<class CCharString, class C3DMeshVolume> *, unsigned int, struct std::pair<class CChar
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@VCCharString@@VC3DMeshVolume@@@std@@IU12@@std@@YIPAU?$pair@VCCharString@@VC3DMeshVolume@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6FF40; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_X1; best evidence, one source): the retail caller 0x00A72DD0 (C3DMeshVolume>>>::_M_insert_overflow) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?UninitFillN_SPairCharStringNamedCountedPointer_00a6ff40@@YIPAUSPairCharStringNamedCountedPointer@@PAU1@KABU1@....
// Model: the caller 0x00A72DD0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at c905c9bc81).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* block);
class CCharString {
public:
    void* PStringData;
    CCharString(const CCharString& other);                  
};
#include "engine/CCountedPointer.h"
class CContainmentVolume;
class C3DMeshVolume {                                       
public:
    CCharString                         Name;               
    CCountedPointer<CContainmentVolume> ConvexVolume;       
};
namespace std {
struct __false_type { __false_type() { } };
template <class _Tp> inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
    pair(const pair<_T1, _T2>& __o) : first(__o.first), second(__o.second) { }
};
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _InputIter, class _ForwardIter>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&)
{
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template <class _ForwardIter, class _Size, class _Tp>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&)
{
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
template <class _ForwardIterator>
__declspec(noinline) void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&)
{
    for (; __first != __last; ++__first)
        __first->first.PStringData = 0;
}
template <class _ForwardIterator>
inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last) { __destroy_aux(__first, __last, __false_type()); }
template <class T> class allocator { };
template <class T, class _Alloc = allocator<T> > class vector {
public:
    typedef T* pointer;
    typedef unsigned int size_type;
    T* _M_start;                                            
    T* _M_finish;                                           
    T* _M_end_of_storage;                                   
    size_type size() const { return size_type(this->_M_finish - this->_M_start); }
    T* allocate(size_type __n) { return __n != 0 ? (T*)malloc(__n * sizeof(T)) : 0; }
    void deallocate(T* __p) { if (__p != 0) free(__p); }
    void _M_clear()
    {
        _Destroy(this->_M_start, this->_M_finish);
        deallocate(this->_M_start);
    }
    void _M_set(pointer __s, pointer __f, pointer __e)
    {
        this->_M_start = __s;
        this->_M_finish = __f;
        this->_M_end_of_storage = __e;
    }
protected:
    void _M_insert_overflow(pointer __position, const T& __x, const __false_type&, size_type __fill_len, bool __atend);
};
template <class T, class _Alloc>
void vector<T, _Alloc>::_M_insert_overflow(pointer __position, const T& __x, const __false_type&, size_type __fill_len, bool __atend)
{
    const size_type __old_size = size();
    const size_type __len = __old_size + (max)(__old_size, __fill_len);

    pointer __new_start = allocate(__len);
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
}
typedef std::pair<CCharString, C3DMeshVolume> SStringKeyedChunk;

template std::pair<CCharString, C3DMeshVolume> * __fastcall std::__uninitialized_fill_n<std::pair<CCharString, C3DMeshVolume> *, unsigned int, std::pair<CCharString, C3DMeshVolume> >(std::pair<CCharString, C3DMeshVolume> *, unsigned int, std::pair<CCharString, C3DMeshVolume> const &, std::__false_type const &);
