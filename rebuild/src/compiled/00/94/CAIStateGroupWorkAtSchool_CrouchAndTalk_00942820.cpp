// CAIStateGroup_WorkAtSchool::CrouchAndTalk(float) -- crouch and talk to a child: the into/loop/out-of animation triple
// Leaf: ?CrouchAndTalk@CAIStateGroup_WorkAtSchool@@IAE_NM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00942820, length 121 bytes (+ int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (x3), CAIStateGroup_WorkAtSchool::
// PlayLoop(float, const CCharString&, const CCharString&, const CCharString&) @ 0x009426D0, CCharString::
// ~CCharString @ 0x0099EAE0 (x3).
//
// Shape: `return PlayLoop(time, "..._INTO", "..._LOOP", "..._OUTOF");` -- three implicit-conversion
// temporaries (CCharString(const char*, long = -1)) built right to left (OUTOF first, at the highest frame
// word), each re-addressed with `lea` when pushed, destroyed in reverse construction order after the call;
// the bool result rides in bl across the three destructors. `this` is the PDB header layout (no members used).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_CROUCHANDTALK_DECL
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_PLAYLOOP_DECL
#include "fable_string.h"
#include "engine/CAIStateGroup_WorkAtSchool.h"

bool CAIStateGroup_WorkAtSchool::CrouchAndTalk(float time)
{
    return PlayLoop(time, "ST_CROUCH_TALK_TO_CHILD_INTO", "ST_CROUCH_TALK_TO_CHILD_LOOP",
                    "ST_CROUCH_TALK_TO_CHILD_OUTOF");
}