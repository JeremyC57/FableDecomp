// struct std::pair<unsigned __int64, class NScript::CRuntimeScriptedEntityPersist::CPersistInfo> * __fastcall std::__copy<struct std::pair<unsigned __int64, class NScript::CRuntimeScriptedEntityPersist:
// Leaf: ??$__copy@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@PAU12@H@std@@YIPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB9C80; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00CBBDA0 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Copy_PairUInt64PersistInfo_00cb9c80@@YIPAUPairUInt64PersistInfo@@PAU1@00USRandomAccessIteratorTag@@PAJ@Z.
// Model: the caller 0x00CBBDA0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include <stddef.h>
class CCharString {
public:
    void* PData;                                          
    const CCharString& operator=(const CCharString& other);     
    ~CCharString();                                       
};
namespace std {
template <class _T1, class _T2> struct pair {
    _T1 first;                                            
    _T2 second;
};
}
namespace NScript {
class CRuntimeScriptedEntityPersist {
public:
    class CPersistInfo {                                  
    public:
        unsigned __int64 UID;                             
        CCharString PersistScript;                        
    };
};
}
typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> _Elem;
namespace std {
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class _Tp> class allocator { public: allocator() { } };
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};
template <class _Tp, class _Alloc>
class _Vector_base {
public:
    _Tp* _M_start;                                               
    _Tp* _M_finish;                                              
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;      
};
template <class _RandomAccessIter, class _OutputIter, class _Distance>                   
__declspec(noinline) _OutputIter __fastcall __copy(_RandomAccessIter __first, _RandomAccessIter __last,
                                                   _OutputIter __result, const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
template <class _Tp>
inline _Tp* __copy_ptrs(_Tp* __first, _Tp* __last, _Tp* __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (ptrdiff_t*)0);
}
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator>
inline void __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&)
{
    for ( ; __first != __last; ++__first)
        _Destroy(&*__first);
}
template <class _Tp> inline void _Destroy(_Tp* __first, _Tp* __last) { __destroy_aux(__first, __last, __false_type()); }
template <class _Tp, class _Alloc = allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
public:
    typedef _Tp* pointer;
    typedef _Tp* iterator;
    typedef __false_type _TrivialAss;
    iterator erase(iterator __first, iterator __last)
    {
        pointer __i = __copy_ptrs(__last, this->_M_finish, __first, _TrivialAss());
        _Destroy(__i, this->_M_finish);
        this->_M_finish = __i;
        return __first;
    }
};
}
template std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> * __fastcall std::__copy<std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> *, std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> *, int>(std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> *, std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> *, std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> *, std::random_access_iterator_tag const &, int *);
