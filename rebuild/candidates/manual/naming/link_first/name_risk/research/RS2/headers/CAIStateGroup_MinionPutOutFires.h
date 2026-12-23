#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONPUTOUTFIRES_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONPUTOUTFIRES_H
#ifdef FABLE_RETAIL_MINIONPUTOUTFIRES_PASS27
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
class CThingBuilding;
// Original Ego_r layout and retail Update agree on the building handle at 0x14.
class CAIStateGroup_MinionPutOutFires : public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Update();
    virtual bool IsRunnable();
    virtual void Cleanup();
private:
    bool PutOutFire();
#ifdef FABLE_RETAIL_GOTOWELL_PASS29
    bool GoToWell();
#endif
    CIntelligentPointer<CThingBuilding> PBuildingOnFire;
#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONPUTOUTFIRES_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x009020B4 CAIStateGroup_MinionPutOutFires::Alloc, which tail-jumps to it): the out-of-line
    // default constructor 0x008FF003 ??0CAIStateGroup_MinionPutOutFires@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static factory
    // ?Alloc@CAIStateGroup_MinionPutOutFires@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Also the vtable-slot-12 override
    // ?Update@CAIStateGroup_MinionPutOutFires@@UAEXXZ (Ego_r.pdb + FableWin.pdb; public virtual): CAIStateGroupBase::Update is pure, so
    // without it the class is abstract. Declarations only, no layout change.
public:
    CAIStateGroup_MinionPutOutFires();                                    // 0x008FF003
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
    public: 
#endif
};
FABLE_STATIC_ASSERT_AT(12, sizeof(CAIStateGroup_MinionPutOutFires)==0x1c);
#endif
#endif
