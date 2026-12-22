#ifndef FABLE_ENGINE_CTCPARTICLEATTACHER_H
#define FABLE_ENGINE_CTCPARTICLEATTACHER_H
// CTCParticleAttacher : CTCBase. Members: Ego_r.pdb type record. Declarations only; add the other methods when a row needs them.
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CParticleAttacherDef;
class CTCParticleAttacher : public CTCBase {
public:
    void DetachParticles();                                  // 0x007F8860
private:
    CDefPointer<const CParticleAttacherDef> PDef;
    std::vector<CIntelligentPointer<CThing> > ParticleList;
};
FABLE_STATIC_ASSERT(sizeof(CTCParticleAttacher) == 0x1c);
#endif
