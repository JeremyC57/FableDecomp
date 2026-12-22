// public: struct std::pair<unsigned long, class NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>> const * __thiscall CVectorMap<unsigned long, class NParticleEngine::CParticleUpda
// Leaf: ?LowerBound@?$CVectorMap@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@U?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@2@@@QBEPBU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF2C50; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x00AF3080 (long>::GetUpdateParam) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?LowerBound@?$CVectorMap@KVC3DMeshVolume@@V?$CKeyPairCompareLess@KVC3DMeshVolume@@@@@@QBEPAU?$pair@KVC3DMeshVo....
// Model: the caller 0x00AF3080's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 6ddb236f0f).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x00B075D0 binds this address as ?LowerBound@?$CVectorMap@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@2@@@QBE
//   0x00B08530 binds this address as ?LowerBound@?$CVectorMap@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@2@@@QBE
//   0x00B087C0 binds this address as ?LowerBound@?$CVectorMap@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@V?$CParticleUpdateCCompareParamDesc@K@?$CParticleUpdateParameters@KK@2@@@QBE
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "engine/C3DVector.h"
namespace std {
template <class T1, class T2> struct pair { T1 first; T2 second; };
}
template <class T> struct CAllocProxy { T* _M_data; };
template <class T> struct CVector {                     
    T* _M_start; T* _M_finish; CAllocProxy<T> _M_end_of_storage;
};
template <class K, class V, class C> class CVectorMap { public:    
    typedef std::pair<K, V> value_type;
    typedef const value_type* const_iterator;
    CVector<value_type> Data;                           
    C                   Compare;                        
    bool                Dirty;                          
    const_iterator LowerBound(const K& key) const;      
    const_iterator end() const { return Data._M_finish; }
    const_iterator find(const K& key) const
    {
        const_iterator i = LowerBound(key);
        return (i == end() || key < i->first) ? end() : i;
    }
};
#pragma auto_inline(off)
template <class K, class V, class C>
typename CVectorMap<K, V, C>::const_iterator CVectorMap<K, V, C>::LowerBound(const K& key) const
{
    const_iterator first = Data._M_start;
    int len = Data._M_finish - first;
    while (len > 0) {
        int half = len / 2;
        const_iterator middle = first + half;
        if (middle->first < key) {
            first = middle + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return first;
}
#pragma auto_inline(on)
namespace NParticleEngine {
template <class A, class B> class CParticleUpdateParameters;
template <class A, class B> class CParticleUpdateParamCallback { public:
    virtual ~CParticleUpdateParamCallback();
    virtual bool GetUpdateParam(C3DVector& result, unsigned long index, float timeScale, bool flag,
                                const CParticleUpdateParameters<A, B>& params, unsigned long depth);    
};
template <class A, class B> class CParticleUpdateParamDesc { public:
    virtual ~CParticleUpdateParamDesc();
    CParticleUpdateParamCallback<A, B>* Callback;       
    unsigned long                       Index;          
    bool GetUpdateParam(C3DVector& result, float timeScale, bool flag,
                        const CParticleUpdateParameters<A, B>& params, unsigned long depth) const
    {
        return Callback->GetUpdateParam(result, Index, timeScale, flag, params, depth);
    }
};
template <class A, class B> class CParticleUpdateParameters { public:         
    template <class K> struct CParticleUpdateCCompareVector { };
    template <class K> struct CParticleUpdateCCompareParamDesc { };
    void* __vftable;                                                                             
    CVectorMap<A, C3DVector, CParticleUpdateCCompareVector<A> >                         VectorParams;    
    CVectorMap<A, CParticleUpdateParamDesc<A, B>, CParticleUpdateCCompareParamDesc<A> > UpdateParams;    
    bool GetUpdateParam(C3DVector& result, const A& type, float timeScale, bool flag, unsigned long depth) const;
};
template <class A, class B>
bool CParticleUpdateParameters<A, B>::GetUpdateParam(C3DVector& result, const A& type, float timeScale, bool flag, unsigned long depth) const
{
    if (type) {
        typename CVectorMap<A, CParticleUpdateParamDesc<A, B>, CParticleUpdateCCompareParamDesc<A> >::const_iterator i = UpdateParams.find(type);
        if (i != UpdateParams.end() && depth < 10)
            return i->second.GetUpdateParam(result, timeScale, flag, *this, depth + 1);
    }
    return false;
}
}

template std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> > const * CVectorMap<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareParamDesc<unsigned long> >::LowerBound(unsigned long const &) const;
