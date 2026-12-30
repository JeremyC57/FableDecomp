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
#ifdef FABLE_RETAIL_CTCPARTICLEATTACHMENTTRACKER_UPDATEATTACHEDPARTICLES
    // Opt-in (row 0x00703590): all three PDBs, public. Declaration only: no layout change.
    void UpdateAttachedParticles(float time);                        // 0x0071A9C0
#endif
private:
    std::list<CIntelligentPointer<CThing> > AttachedParticles;
#ifdef FABLE_RETAIL_VT_CTCPARTICLEATTACHMENTTRACKER
// Off by default. Constructor and virtual functions as in Ego_r.pdb and FableWin.pdb; class table 0x01241AB4, slot beside each. Declarations only.
public:
    CTCParticleAttachmentTracker(CThing& thing);
    virtual ETCInterfaceType GetInterfaceType() const;                                              // slot 21
    virtual CCharString GetClassTypeName() const;                                                   // slot 22
    virtual void OnSetInLimbo(bool);                                                                // slot 16
#endif // FABLE_RETAIL_VT_CTCPARTICLEATTACHMENTTRACKER
};
#endif
