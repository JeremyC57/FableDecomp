//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Not defined in this TU: forces a real call, matching retail (the default
//   constructor is a separately compiled function, not inlined here).
//   VC7.1 STL <xmemory> stateless allocator: Cons_val is a member function
//   (this = the allocator instance, in ecx, unused because the type carries
//   no state) taking the single pointer to default-construct as its only
//   real (stack) argument.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00445920 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetMouseWheelMovement@CGamePlayerInterface@@QBEMABVCInputEvent@@@Z
// Flags: /O2 /Oy /W3
// CInputProcessGameBase::GetMouseWheelMovement at 00687D40 calls this wrapper.
#include <stddef.h>
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CGamePlayerInterface.h"

float CGamePlayerInterface::GetMouseWheelMovement(const CInputEvent& event) const
{
    return event.GetMouseWheelMovement();
}
