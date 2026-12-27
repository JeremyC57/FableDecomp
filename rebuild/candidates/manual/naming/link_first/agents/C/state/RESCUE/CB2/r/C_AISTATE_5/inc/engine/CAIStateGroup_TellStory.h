#ifndef FABLE_ENGINE_CAISTATEGROUP_TELLSTORY_H
#define FABLE_ENGINE_CAISTATEGROUP_TELLSTORY_H
// CAIStateGroup_TellStory: retail RTTI .?AVCAIStateGroup_TellStory@@ derives CAIStateGroup_WorkAtSchool (rtti_bases.tsv);
// Ego_r.pdb sizeof 0x14, no own members. Overrides of the retail vftable, both PDBs (protected virtual):
//   ?IsRunnable@CAIStateGroup_TellStory@@MAE_NXZ 0x00942D40, ?Update@CAIStateGroup_TellStory@@MAEXXZ 0x00942EE0;
//   ?StandAndAct@CAIStateGroup_TellStory@@IAEXM@Z (protected).
// Needs FABLE_RETAIL_CAISTATEGROUPBASE + _MEMBERS (the base declares the slots).
#ifndef FABLE_RETAIL_WORKATSCHOOL_MOVE
#define FABLE_RETAIL_WORKATSCHOOL_MOVE
#endif
#include "engine/CAIStateGroup_WorkAtSchool.h"
class CAIStateGroup_TellStory : public CAIStateGroup_WorkAtSchool {
#ifdef FABLE_RETAIL_CAISTATEGROUP_TELLSTORY_ALLOC_UNIT   // opt-in (account C, 2026-12-26), off by default: the other members that Ego_r.pdb and FableWin.pdb name and the Alloc file needs; declarations only, no layout change
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();          // 0x0090248A
#endif
protected:
    virtual bool IsRunnable();
    virtual void Update();
    void StandAndAct(float duration);
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CAIStateGroup_TellStory) == 0x14);
#endif
