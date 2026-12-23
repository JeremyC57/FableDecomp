#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONFINDPERSONALSPACE_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONFINDPERSONALSPACE_H
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;
// Original complete class: Ego_r member PThingCreature+14 and both PDB methods.
class CAIStateGroup_MinionFindPersonalSpace:public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsRunnable();
    virtual void Update();

public:
private:
 bool IsSpaceInvader(const CThingCreatureBase& creature)const;
 CIntelligentPointer<CThingCreatureBase> PThingCreature;
#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONFINDPERSONALSPACE_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00901F31 CAIStateGroup_MinionFindPersonalSpace::Alloc, which tail-jumps to it): the out-of-line
    // default constructor 0x008FEC21 ??0CAIStateGroup_MinionFindPersonalSpace@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static
    // factory ?Alloc@CAIStateGroup_MinionFindPersonalSpace@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Declarations only, no
    // layout change.
public:
    CAIStateGroup_MinionFindPersonalSpace();                              // 0x008FEC21
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(13, sizeof(CAIStateGroup_MinionFindPersonalSpace)==0x1c);
#endif
