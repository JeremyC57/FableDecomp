// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CPARTICLEUPDATEPARAMCALLBACK
#ifndef FABLE_ENGINE_CPARTICLEUPDATEPARAMCALLBACK_H
#define FABLE_ENGINE_CPARTICLEUPDATEPARAMCALLBACK_H
#include "rebuild_abi.h"
class C3DVector;
namespace NParticleEngine { template<class, class> class CParticleUpdateParameters; }
#include "engine/CBaseClassNonCopyable.h"
namespace NParticleEngine {
template<class TKey, class TParam>
class CParticleUpdateParamCallback : public CBaseClassNonCopyable {
public:
    virtual bool GetUpdateParam(C3DVector&, unsigned long, float, bool, const NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long>&, unsigned long); // slot 1 (new)
    // the destructor is implicit (compiler-made in the PDBs)
};
}
#endif
#endif
