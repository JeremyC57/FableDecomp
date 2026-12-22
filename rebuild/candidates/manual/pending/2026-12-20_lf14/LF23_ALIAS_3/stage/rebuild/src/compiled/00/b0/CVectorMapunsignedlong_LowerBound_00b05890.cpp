// public: struct std::pair<unsigned long, class C3DVector> const * __thiscall CVectorMap<unsigned long, class C3DVector, struct NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::
// Leaf: ?LowerBound@?$CVectorMap@KVC3DVector@@U?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@@QBEPBU?$pair@KVC3DVector@@@std@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B05890; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x00B059F0 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?LowerBound@?$CVectorMap@KVC3DMeshVolume@@V?$CKeyPairCompareLess@KVC3DMeshVolume@@@@@@QBEPAU?$pair@KVC3DMeshVo....
// Model: the caller 0x00B059F0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 6ddb236f0f).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x00B10B10 binds this address as ?LowerBound@?$CVectorMap@KVC3DVector@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@@QBEPBU?$pair@KVC3DVector@@@
//   0x00B20BA0 binds this address as ?LowerBound@?$CVectorMap@KVC3DVector@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@@QBEPBU?$pair@KVC3DVector@@@
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "engine/CBaseClass.h"                          
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#pragma auto_inline(off)
#pragma auto_inline(on)
namespace NParticleEngine {
template <class A, class B> class CParticleUpdateParamCallback;
template <class A, class B> class CParticleUpdateParamDesc : public CBaseClass {    
public:
    CParticleUpdateParamCallback<A, B>* Callback;            
    unsigned long                       Data;                
};
template <class A, class B> class CParticleUpdateParameters {
public:
    template <class K> struct CParticleUpdateCCompareVector {
        bool operator()(const K& key, const std::pair<K, C3DVector>& entry) const { return key < entry.first; }
    };
    template <class K> struct CParticleUpdateCCompareParamDesc {
        bool operator()(const K& key, const std::pair<K, CParticleUpdateParamDesc<A, B> >& entry) const { return key < entry.first; }
    };
    typedef CVectorMap<A, C3DVector, CParticleUpdateCCompareVector<A> >                         CVectorParamMap;
    typedef CVectorMap<A, CParticleUpdateParamDesc<A, B>, CParticleUpdateCCompareParamDesc<A> > CUpdateParamMap;

    virtual ~CParticleUpdateParameters();
    CVectorParamMap VectorParams;                            
    CUpdateParamMap UpdateParams;                            

    bool GetVectorParam(C3DVector& vector, const A& key) const;
    bool GetUpdateParamDesc(CParticleUpdateParamDesc<A, B>& desc, const A& key) const;
};
}
namespace NParticleEngine {
template <class A, class B>
bool CParticleUpdateParameters<A, B>::GetVectorParam(C3DVector& vector, const A& key) const
{
    if (key) {
        typename CVectorParamMap::const_iterator it = VectorParams.Find(key);
        if (it != VectorParams.end()) {
            vector = it->second;
            return true;
        }
    }
    return false;
}
}

template std::pair<unsigned long, C3DVector> const * CVectorMap<unsigned long, C3DVector, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareVector<unsigned long> >::LowerBound(unsigned long const &) const;
