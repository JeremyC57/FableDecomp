// Free-function forwarder VC7.1 tail-calls (`jmp rel32`): same signature, no cleanup.
// Leaf: ?OnDie@CThingPhysical@@MAEXXZ
#define FABLE_RETAIL_CTHINGPHYSICAL_SELFROWS_HP_G1PP2_2
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CThingPhysical.h"
extern "C" void ForwardTarget_004c7d50();

void CThingPhysical::OnDie()
{ ForwardTarget_004c7d50(); }
