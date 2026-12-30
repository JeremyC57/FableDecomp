// CAIStateGroup_WorkAtSchool::StandAndTeach(float) -- teach the class: the ST_TEACH into/loop/out-of animation triple
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009428A0, length 121 bytes (+ int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (x3), CAIStateGroup_WorkAtSchool::
// PlayLoop(float, const CCharString&, const CCharString&, const CCharString&) @ 0x009426D0, CCharString::
// ~CCharString @ 0x0099EAE0 (x3).
// Name: StandAndTeach stands in all three PDBs; the row beside it, 0x00942820 (the ST_CROUCH_TALK_TO_CHILD_* triple), is CrouchAndTalk.
//
// Shape: `return PlayLoop(time, "ST_TEACH_INTO", "ST_TEACH_LOOP", "ST_TEACH_OUTOF");` -- three implicit-
// conversion temporaries (CCharString(const char*, long = -1)) built right to left (OUTOF first), re-addressed
// with `lea` when pushed, destroyed in reverse order after the call; the bool result rides in bl.
// Leaf: ?StandAndTeach@CAIStateGroup_WorkAtSchool@@IAE_NM@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_STANDANDTEACH_DECL
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_PLAYLOOP_DECL
#include "fable_string.h"
#include "engine/CAIStateGroup_WorkAtSchool.h"

bool CAIStateGroup_WorkAtSchool::StandAndTeach(float time)
{
    return PlayLoop(time, "ST_TEACH_INTO", "ST_TEACH_LOOP", "ST_TEACH_OUTOF");
}