// CVillageDef::Validate(const CValidateDefinitionInitBase& init, const CCharString& name) const -- a village with the task VILLAGE_TASK_PATROL needs the name of a patrol track; the report of the error is compiled out, the two conditions stay
// Leaf: ?Validate@CVillageDef@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FE670, length 63 bytes. `ret 8`.
// Name: Ego_r.pdb and FableWin.pdb.
// Text: as the first check in FableWin.pdb's build of this function: `find`, then an error report when both conditions hold. The report is not in this build.
// Callees: std::__find(const EVillageTaskType*, const EVillageTaskType*, const EVillageTaskType&, const random_access_iterator_tag&) @ 0x0065D9EE
//   (__fastcall: first in ecx, last in edx), CDefString::operator==(const char*) @ 0x005B3440 with the empty string @ 0x0122D70E.
// Shape: the compiler sees the body of __find and calls it (FIND_NOINLINE_BODY): the end pointer stays in edi across the call and the empty tag lies in the
//   high byte of a frame dword (`lea eax,[esp+0Bh]`).
// Class: engine/CVillageDef.h: Tasks +0x28, PatrolTrackName +0x34.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_EQUALS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CVillageDef.h"

void CVillageDef::Validate(const CValidateDefinitionInitBase&, const CCharString&) const
{
    std::vector<EVillageTaskType>::const_iterator it = std::find(Tasks.begin(), Tasks.end(), VILLAGE_TASK_PATROL);
    if (it != Tasks.end() && PatrolTrackName == "") { }
}
#ifdef _MSC_VER
#pragma optimize("s", on)     // __find 0x0065D9EE is built for size in Fable.exe; VC7.1 gives a function template the mode at the end of the file
#endif
