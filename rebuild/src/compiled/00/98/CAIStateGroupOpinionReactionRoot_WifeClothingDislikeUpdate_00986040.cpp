// CAIStateGroup_OpinionReactionRoot::WifeClothingDislikeUpdate() -- the opinion reaction handler for a wife's "dislike" attitude (clothing variant):
//   WifeClothingUpdate(OPINION_ATTITUDE_TYPE_WIFE_DISLIKE)
// Leaf: ?WifeClothingDislikeUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00986040, 8 bytes: push 0x10 ; call CAIStateGroup_OpinionReactionRoot::WifeClothingUpdate 0x00985F40 ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?WifeClothingDislikeUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); the callee WifeClothingUpdate is the landed row 0x00985F40; the value 16 is
//   OPINION_ATTITUDE_TYPE_WIFE_DISLIKE in engine/EOpinionAttitudeType.h.
// Model: engine/CAIStateGroup_OpinionReactionRoot.h, the polymorphic FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE branch, with the
//   add-only opt-in FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEATTITUDEUPDATES (agent BEH) declaring the twenty wrappers.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEATTITUDEUPDATES
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
bool CAIStateGroup_OpinionReactionRoot::WifeClothingDislikeUpdate()
{
    return WifeClothingUpdate(OPINION_ATTITUDE_TYPE_WIFE_DISLIKE);
}