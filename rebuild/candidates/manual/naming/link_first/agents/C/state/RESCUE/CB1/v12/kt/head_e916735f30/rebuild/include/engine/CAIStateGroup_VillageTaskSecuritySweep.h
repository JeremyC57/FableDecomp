#ifndef FABLE_ENGINE_CAISTATEGROUP_VILLAGETASKSECURITYSWEEP_H
#define FABLE_ENGINE_CAISTATEGROUP_VILLAGETASKSECURITYSWEEP_H

#ifdef FABLE_RETAIL_VILLAGETASK_SECURITYSWEEP_UPDATE_PASS24
#include "engine/CAIStateGroupBase.h"
#include "engine/CVillageTaskSecuritySweep.h"

class CTCVillageMember;

class CAIStateGroup_VillageTaskSecuritySweep : public CAIStateGroupBase {
public:
    virtual void Update();
private:
    CTCVillageMember* PTCVillageMember;
    CIntelligentPointer<CVillageTaskSecuritySweep> PTask;
#ifdef FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKSECURITYSWEEP_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x009023E2 CAIStateGroup_VillageTaskSecuritySweep::Alloc, which tail-jumps to it): the out-of-line
    // default constructor 0x008FFA86 ??0CAIStateGroup_VillageTaskSecuritySweep@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static
    // factory ?Alloc@CAIStateGroup_VillageTaskSecuritySweep@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Declarations only, no
    // layout change.
public:
    CAIStateGroup_VillageTaskSecuritySweep();                             // 0x008FFA86
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};

FABLE_STATIC_ASSERT_AT(18, sizeof(CAIStateGroup_VillageTaskSecuritySweep) == 0x20);
#endif
#endif
