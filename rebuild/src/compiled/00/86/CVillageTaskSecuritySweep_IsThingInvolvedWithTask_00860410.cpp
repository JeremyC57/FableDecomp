//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CVillageTaskSecuritySweep::IsThingInvolved @ 0x00860410
//   add ecx,0x8; call helper; sub eax,[esp+4]; neg;sbb;inc; ret 4
//   Return whether the current assignee (helper over the +0x8 subobject) equals arg.
//   Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?IsThingInvolvedWithTask@CVillageTaskSecuritySweep@@UBE_NABVCThing@@@Z); evidence: RTTI vtable slot + PDB name set.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00860410 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsThingInvolvedWithTask@CVillageTaskSecuritySweep@@UBE_NABVCThing@@@Z
// Flags: /O2 /Oy /W3
// Both the task and its assignee use the shared engine declarations.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP
#include "engine/CThing.h"
#include "engine/CVillageTaskSecuritySweep.h"

bool CVillageTaskSecuritySweep::IsThingInvolvedWithTask(const CThing& creature) const
{
    return CreatureAssignedToTask == &creature;
}
