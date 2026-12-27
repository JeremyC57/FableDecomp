#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONREACTTOCORPSE_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONREACTTOCORPSE_H

#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"

class CThingDeadCreature;

// Original Ego_r/FableWin names and field lists. Native vtable 0x0128B488.
class CAIStateGroup_MinionReactToCorpse : public CAIStateGroupBase {
public:
    virtual void OnActivate();
    virtual void Cleanup();
    virtual bool IsRunnable();
    virtual void Update();
private:
    CIntelligentPointer<CThingDeadCreature> PDeadThing;
#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCORPSE_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x009020E0 CAIStateGroup_MinionReactToCorpse::Alloc, which tail-jumps to it): the out-of-line
    // default constructor 0x008FF09A ??0CAIStateGroup_MinionReactToCorpse@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static factory
    // ?Alloc@CAIStateGroup_MinionReactToCorpse@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Declarations only, no layout change.
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCORPSE_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x008FF09A), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_MinionReactToCorpse();                                  // 0x008FF09A
#endif
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};

FABLE_STATIC_ASSERT_AT(20, sizeof(CAIStateGroup_MinionReactToCorpse) == 0x1C);
#endif
