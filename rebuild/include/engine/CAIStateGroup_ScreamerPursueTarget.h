#ifndef FABLE_ENGINE_CAISTATEGROUP_SCREAMERPURSUETARGET_H
#define FABLE_ENGINE_CAISTATEGROUP_SCREAMERPURSUETARGET_H
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
// 0096DF50: both donors and native vtable 0128CF44 identify the public Update and OnReplace.
class CAIStateGroup_ScreamerPursueTarget : public CAIStateGroupBase {
public:
    virtual void Update();
    virtual void OnReplace();
private:
    CIntelligentPointer<CThing> PTarget;
    unsigned long TickToGetAggressive;
#ifdef FABLE_RETAIL_CAISTATEGROUP_SCREAMERPURSUETARGET_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00902CED CAIStateGroup_ScreamerPursueTarget::Alloc, which tail-jumps to it): the out-of-line
    // default constructor 0x00901A89 ??0CAIStateGroup_ScreamerPursueTarget@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static
    // factory ?Alloc@CAIStateGroup_ScreamerPursueTarget@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Declarations only, no
    // layout change.
public:
    // R1: compiler-generated in Ego_r + FableWin
#ifndef FABLE_RETAIL_CAISTATEGROUP_SCREAMERPURSUETARGET_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x00901A89), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_ScreamerPursueTarget();                                 // 0x00901A89
#endif
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CAIStateGroup_ScreamerPursueTarget)==0x20);
#endif
