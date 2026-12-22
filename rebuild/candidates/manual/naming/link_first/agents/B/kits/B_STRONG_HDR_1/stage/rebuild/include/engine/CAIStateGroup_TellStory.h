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
protected:
    virtual bool IsRunnable();
    virtual void Update();
    void StandAndAct(float duration);
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_TellStory) == 0x14);
#endif
