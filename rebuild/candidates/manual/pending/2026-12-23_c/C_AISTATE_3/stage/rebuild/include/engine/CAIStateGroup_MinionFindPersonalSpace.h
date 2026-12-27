#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONFINDPERSONALSPACE_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONFINDPERSONALSPACE_H
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;
// Original complete class: Ego_r member PThingCreature+14 and both PDB methods.
class CAIStateGroup_MinionFindPersonalSpace:public CAIStateGroupBase {
public:virtual void Update();
private:
 bool IsSpaceInvader(const CThingCreatureBase& creature)const;
 CIntelligentPointer<CThingCreatureBase> PThingCreature;
#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONFINDPERSONALSPACE_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00901F31 CAIStateGroup_MinionFindPersonalSpace::Alloc, which tail-jumps to it): the out-of-line
    // default constructor 0x008FEC21 ??0CAIStateGroup_MinionFindPersonalSpace@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static
    // factory ?Alloc@CAIStateGroup_MinionFindPersonalSpace@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Declarations only, no
    // layout change.
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_MINIONFINDPERSONALSPACE_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x008FEC21), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_MinionFindPersonalSpace();                              // 0x008FEC21
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONFINDPERSONALSPACE_OVERRIDES   // opt-in (account C, 2026-12-26): the own virtual functions of the class table that the branch leaves out, names and letters of the PDBs
public:
    virtual bool IsRunnable();                                                   // slot 11 0x0092E950
public:
#endif
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(13, sizeof(CAIStateGroup_MinionFindPersonalSpace)==0x1c);
#endif
