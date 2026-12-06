// CAIStateGroup_OpinionReactionRoot::WifeFeelingNeutralUpdate() -- the opinion reaction handler for a wife's "neutral" attitude (feeling variant):
//   WifeFeelingUpdate(OPINION_ATTITUDE_TYPE_WIFE_NEUTRAL)
// Leaf: ?WifeFeelingNeutralUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00983030, 8 bytes: push 0xf ; call CAIStateGroup_OpinionReactionRoot::WifeFeelingUpdate 0x00982EB0 ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?WifeFeelingNeutralUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); the callee WifeFeelingUpdate is the landed row 0x00982EB0; the value 15 is
//   OPINION_ATTITUDE_TYPE_WIFE_NEUTRAL in engine/EOpinionAttitudeType.h.
// Model: engine/CAIStateGroup_OpinionReactionRoot.h, the polymorphic FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE branch, with the
//   add-only opt-in FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEATTITUDEUPDATES (agent BEH) declaring the twenty wrappers.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEATTITUDEUPDATES
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
bool CAIStateGroup_OpinionReactionRoot::WifeFeelingNeutralUpdate()
{
    return WifeFeelingUpdate(OPINION_ATTITUDE_TYPE_WIFE_NEUTRAL);
}