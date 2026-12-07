#ifndef FABLE_ENGINE_CAISTATEGROUP_VERSUSROCKTROLL_H
#define FABLE_ENGINE_CAISTATEGROUP_VERSUSROCKTROLL_H
#include "engine/CAIStateGroup_VersusEnemyBase.h"
class CAIStateGroup_VersusRockTroll : public CAIStateGroup_VersusEnemyBase {
protected:
    virtual void Update();
#ifdef FABLE_RETAIL_CAISTATEGROUP_VERSUSROCKTROLL_R1_DECLS
    // Agent BEH39 (row 0x00902E75 CAIStateGroup_VersusRockTroll::Alloc, R1 implicit ctor): declarations only, no layout change. Retail vftable
    // 0x0128D21C slot 11 0x00962C10 ?IsRunnable@CAIStateGroup_VersusRockTroll@@MAE_NXZ (protected virtual; Ego_r.pdb + FableWin.pdb, landed) and the
    // static factory ?Alloc@CAIStateGroup_VersusRockTroll@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb).
    virtual bool IsRunnable();                                            // slot 11 0x00962C10
public:
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();               // 0x00902E75
#endif
private:
    bool GoClockwise;
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CAIStateGroup_VersusRockTroll)==0x20);
#endif
