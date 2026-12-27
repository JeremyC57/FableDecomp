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
#ifdef FABLE_RETAIL_CTCPARTICLEATTACHER_LIFETIME
    // Opt-in (rows 0x004DE7FD 0x004E0BF6 0x004E0BDA 0x004E0BBD 0x004DE823 0x004DE829 0x004D4A43 0x007F8B50 0x007F8B60 0x007F8860): the rest of the class by Ego_r.pdb and FableWin.pdb. Class table 0x0124176C.
    // The destructor 0x004E0BF6 is the compiler's own (both PDBs), so it is not declared. No layout change.
    CTCParticleAttacher(CThing& thing);                      // 0x004DE7FD
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);     // 0x004E0BBD
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCParticleAttacher", -1); }   // 0x004D4A43
    virtual ETCInterfaceType GetInterfaceType() const;       // slot 21 0x004DE823
    virtual CCharString GetClassTypeName() const;            // slot 22 0x004DE829
    virtual void OnInitialActivate();                        // slot 6 0x007F8B50
    virtual void HandleMessage(const NTCMessages::CMessageBase& message);   // slot 27 0x007F8B60
    void AttachParticles();                                  // 0x007F8890
#endif
private:
    CDefPointer<const CParticleAttacherDef> PDef;
    std::vector<CIntelligentPointer<CThing> > ParticleList;
};
FABLE_STATIC_ASSERT_AT(16, sizeof(CTCParticleAttacher) == 0x1c);
#endif
