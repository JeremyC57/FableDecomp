// public: struct std::pair<long, class CCountedPointer<class NParticleEngine::CParticleEmitter>> * __thiscall CVectorMap<long, class CCountedPointer<class NParticleEngine::CParticleEmitter>, class CKeyP
// Leaf: ?UpperBound@?$CVectorMap@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@@QAEPAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE95E0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_X1; best evidence, one source): the retail caller 0x00AE8B50 (NParticleEngine::CParticleEmitterDatabase::DeleteEmitterTemplate) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?UpperBound_CVectorMap_00ae95e0@CVectorMap_00ae95e0@@QAEPAUSEntry@@ABJ@Z.
// Model: the caller 0x00AE8B50's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at bcbf7b4e7f).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
namespace NParticleEngine {
class CParticleEmitter;
}
struct SCountBlock;
#include "engine/CCountedPointer.h"
namespace std {
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
};
template <class _InputIter, class _OutputIter, class _Distance>
_OutputIter __fastcall __copy(_InputIter __first, _InputIter __last, _OutputIter __result,
                              const random_access_iterator_tag&, _Distance*);
template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&);
template <class _Tp>
inline _Tp* __copy_ptrs(const _Tp* __first, const _Tp* __last, _Tp* __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template <class _ForwardIterator>
inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    __destroy_aux(__first, __last, __false_type());
}
template <class _Tp> struct _STLP_alloc_proxy {              
    _Tp* _M_data;
};
template <class _Tp> class vector {                         
public:
    typedef _Tp* iterator;
    _Tp* _M_start;                                           
    _Tp* _M_finish;                                          
    _STLP_alloc_proxy<_Tp> _M_end_of_storage;                
    iterator end() { return _M_finish; }
    iterator erase(iterator __first, iterator __last)
    {
        _Tp* __i = __copy_ptrs(__last, this->_M_finish, __first, __false_type());
        _Destroy(__i, this->_M_finish);
        this->_M_finish = __i;
        return __first;
    }
};
}
template <class K, class V> class CKeyPairCompareLess { public: };
template <class K, class V, class C> class CVectorMap {
public:
    typedef std::pair<K, V> value_type;
    typedef value_type* iterator;
    std::vector<value_type> m_vector;                       
    C    Compare;                                            
    bool Dirty;                                              
#pragma auto_inline(off)
    __declspec(noinline) iterator LowerBound(const K& key)   
    {
        iterator first = m_vector._M_start;
        long count = m_vector._M_finish - m_vector._M_start;
        while (0 < count) {
            long half = count / 2;
            iterator mid = first + half;
            if (mid->first < key) {
                first = ++mid;
                count -= half + 1;
            }
            else
                count = half;
        }
        return first;
    }
    __declspec(noinline) iterator UpperBound(const K& key)   
    {
        iterator first = m_vector._M_start;
        long count = m_vector._M_finish - m_vector._M_start;
        while (0 < count) {
            long half = count / 2;
            iterator mid = first + half;
            if (!(key < mid->first)) {
                first = ++mid;
                count -= half + 1;
            }
            else
                count = half;
        }
        return first;
    }
#pragma auto_inline(on)
    void Erase(const K& key)
    {
        iterator first = LowerBound(key);
        if (first != m_vector.end())
            m_vector.erase(first, UpperBound(key));
    }
};
namespace NParticleEngine {
struct CSymbolMap { unsigned char m_data[0x24]; };
class CParticleEmitterDatabase {
public:
    CSymbolMap SymbolMap;                                    
    bool       UsingSymbolMap;                               
    CVectorMap<long, CCountedPointer<CParticleEmitter>, CKeyPairCompareLess<long, CCountedPointer<CParticleEmitter> > > Emitters;    
    void DeleteEmitterTemplate(long handle);
};
}

template std::pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> > * CVectorMap<long, CCountedPointer<NParticleEngine::CParticleEmitter>, CKeyPairCompareLess<long, CCountedPointer<NParticleEngine::CParticleEmitter> > >::UpperBound(long const &);
