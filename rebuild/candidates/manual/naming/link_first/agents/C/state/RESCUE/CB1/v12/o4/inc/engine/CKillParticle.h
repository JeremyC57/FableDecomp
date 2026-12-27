#ifndef FABLE_ENGINE_CKILLPARTICLE_H
#define FABLE_ENGINE_CKILLPARTICLE_H
// CKillParticle: the function object with which CTCParticleAttacher (tc_particle_attacher.obj) kills its particles through std::for_each 0x007F8760. Base and operator() from
// the class records of Ego_r.pdb and FableWin.pdb; they list no constructor. Needs FABLE_RETAIL_CTHING and FABLE_RETAIL_CINTELLIGENTPOINTER.
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CKillParticle : public std::unary_function<CIntelligentPointer<CThing>, void> {
public:
    void operator()(CIntelligentPointer<CThing>& particle) const
    {
        if (particle.Get())
            particle->Kill(false);
    }
};
#endif
