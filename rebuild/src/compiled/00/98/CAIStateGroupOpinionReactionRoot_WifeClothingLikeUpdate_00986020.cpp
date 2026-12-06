// CAIStateGroup_OpinionReactionRoot::WifeClothingLikeUpdate() -- the opinion reaction handler for a wife's "like" attitude (clothing variant):
//   WifeClothingUpdate(OPINION_ATTITUDE_TYPE_WIFE_LIKE)
// Leaf: ?WifeClothingLikeUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00986020, 8 bytes: push 0xe ; call CAIStateGroup_OpinionReactionRoot::WifeClothingUpdate 0x00985F40 ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?WifeClothingLikeUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); the callee WifeClothingUpdate is the landed row 0x00985F40; the value 14 is
//   OPINION_ATTITUDE_TYPE_WIFE_LIKE in engine/EOpinionAttitudeType.h.
// Model: engine/CAIStateGroup_OpinionReactionRoot.h, the polymorphic FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE branch, with the
//   add-only opt-in FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEATTITUDEUPDATES (agent BEH) declaring the twenty wrappers.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEATTITUDEUPDATES
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
bool CAIStateGroup_OpinionReactionRoot::WifeClothingLikeUpdate()
{
    return WifeClothingUpdate(OPINION_ATTITUDE_TYPE_WIFE_LIKE);
}