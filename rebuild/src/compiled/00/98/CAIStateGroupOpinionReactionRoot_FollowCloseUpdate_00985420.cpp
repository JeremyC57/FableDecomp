// CAIStateGroup_OpinionReactionRoot::FollowCloseUpdate() -- the close follow reaction: FollowUpdate(2.0f, true)
// Leaf: ?FollowCloseUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00985420, oracle length 13 bytes.
// Retail bytes:  push 1 ; push 40000000h (2.0f) ; call 0x009852C0 ; ret
// NF552 (2026-11-30; F548-1 item 1, PLAN2 P5a class move, NF524 port_onto_header / R522-7): was the generated stand-in
//   CClass_00985420::CallWith2_00985420 (?CallWith2_00985420@CClass_00985420@@QAEXXZ) calling Method(long, long). Now the member
//   engine/CAIStateGroup_OpinionReactionRoot.h declares (_BEHAVIOURS), in the Ego_r.pdb / FableWin.pdb spelling
//   ?FollowCloseUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool), which the table binds to this address from the landed
//   Behaviours initializer 0x01221D20 (Behaviours[35].UpdateFunc, OPINION_REACTION_TYPE_FOLLOW_CLOSE). Ego_r donor order FollowCloseUpdate then
//   FollowFarUpdate 0x00985430 (landed, the same form with FollowUpdate(7.0f, false)). The callee is the landed
//   ?FollowUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NM_N@Z 0x009852C0 (_FOLLOWUPDATE): the pushed 0x40000000 is 2.0f and 1 is true.
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_BEHAVIOURS
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_FOLLOWUPDATE
#include "engine/CAIStateGroup_OpinionReactionRoot.h"

bool CAIStateGroup_OpinionReactionRoot::FollowCloseUpdate()
{
    return FollowUpdate(2.0f, true);
}
