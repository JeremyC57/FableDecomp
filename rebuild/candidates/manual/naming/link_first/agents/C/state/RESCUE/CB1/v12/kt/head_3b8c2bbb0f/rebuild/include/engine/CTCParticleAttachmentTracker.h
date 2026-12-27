#ifndef FABLE_ENGINE_CTCPARTICLEATTACHMENTTRACKER_H
#define FABLE_ENGINE_CTCPARTICLEATTACHMENTTRACKER_H
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
// The original tracker component owns the attached particle list.
class CTCParticleAttachmentTracker : public CTCBase {
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_PARTICLE_ATTACHMENT_TRACKER; }
    void SetParticleAsAttached(CThing&);
private:
    std::list<CIntelligentPointer<CThing> > AttachedParticles;
};
#endif
