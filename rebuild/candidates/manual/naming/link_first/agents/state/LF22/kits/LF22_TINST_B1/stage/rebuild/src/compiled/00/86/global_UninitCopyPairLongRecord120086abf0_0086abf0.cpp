// struct std::pair<long, class CRandomAppearanceMorph::CSkeletalMorph> * __fastcall std::__uninitialized_copy<struct std::pair<long, class CRandomAppearanceMorph::CSkeletalMorph> *, struct std::pair<lon
// Leaf: ??$__uninitialized_copy@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@PAU12@@std@@YIPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086ABF0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x0086CC50 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?UninitCopy_PairLongRecord12_0086abf0@@YIPAUSPairLongRecord12_0086abf0@@PBU1@0PAU1@ABU__false_type@@@Z.
// Model: the caller 0x0086CC50's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* block);
inline void* operator new(unsigned int, void* p) { return p; }
class CDefString
{
public:
    long TablePos;                                    
};
class CRandomAppearanceMorph
{
public:
    class CSkeletalMorph                              
    {
    public:
        long       GroupID;                           
        CDefString Name;                              
        bool       AllowVariation;                    
    };
};
namespace std {
struct __false_type { __false_type() { } };
template <class _Tp> inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }
template <class _T1, class _T2> struct pair
{
    _T1 first;                                        
    _T2 second;                                       
    pair(const pair& __o) : first(__o.first), second(__o.second) { }    
};
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIter> inline void _Destroy(_ForwardIter __first, _ForwardIter __last)
{
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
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
template <class _ForwardIter, class _Size, class _Tp>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&)    
{
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
#pragma auto_inline()
template <class _Tp> class allocator
{
public:
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Tp> class vector                     
{
public:
    _Tp* _M_start;                                    
    _Tp* _M_finish;                                   
    _Tp* _M_end_of_storage;                           

    unsigned int size() const { return (unsigned int)(this->_M_finish - this->_M_start); }
    void _M_clear()
    {
        _Destroy(this->_M_start, this->_M_finish);
        allocator<_Tp>().deallocate(this->_M_start, (unsigned int)(this->_M_end_of_storage - this->_M_start));
    }
    void _M_set(_Tp* __s, _Tp* __f, _Tp* __e)
    {
        this->_M_start = __s;
        this->_M_finish = __f;
        this->_M_end_of_storage = __e;
    }
    void _M_insert_overflow(_Tp* __position, const _Tp& __x, const __false_type&, unsigned int __fill_len, bool __atend);
};
template <class _Tp>
void vector<_Tp>::_M_insert_overflow(_Tp* __position, const _Tp& __x, const __false_type&, unsigned int __fill_len, bool __atend)
{
    const unsigned int __old_size = size();
    const unsigned int __len = __old_size + (max)(__old_size, __fill_len);

    _Tp* __new_start = allocator<_Tp>().allocate(__len);
    _Tp* __new_finish = __new_start;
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
typedef std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> TSkeletalMorphPair;
template std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> * __fastcall std::__uninitialized_copy<std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *>(std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, std::__false_type const &);
