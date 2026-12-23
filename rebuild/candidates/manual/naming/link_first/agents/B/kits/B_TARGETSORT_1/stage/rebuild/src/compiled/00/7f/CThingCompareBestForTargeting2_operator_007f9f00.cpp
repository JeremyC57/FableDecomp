// CThingCompare_BestForTargeting2::operator()(const CThing* a, const CThing* b) const -- order two targeting candidates by the vector comparator's value at their positions
// Leaf: ??RCThingCompare_BestForTargeting2@@QBE_NPBVCThing@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F9F00, 94 bytes (+ int3 padding).
// Callees: CThingCompare_BestForTargeting2::GetThingCompareMultiplier(const CThing*) const @ 0x007F9E70 (x2, results discarded:
//          `fstp st(0)`), CThing::GetPos @ 0x004C73D0 (x2: b first, then a), CVectorCompare_BestForTargeting::
//          GetCompareValueForPoint(const C3DVector&) @ 0x007F9660 (x2, on the comparator member at +4).
// Identity: PDB CThingCompare_BestForTargeting2 (Hero +0, VectorCompare +4, EnemyPreferenceFactor +0x30); the six
//   callers (0x007F9F71..0x007FA243) are the sort helpers of the targeting candidate list.
// Shape: the two multipliers are computed into unused float locals (the multiplication they fed is gone in this build);
//   the positions are references taken b first; both compare values are NAMED float locals (posA's parked in the dead
//   argument slot `[esp+10h]`), then `if (valueA > valueB) return true;` -- `fcomp ; pop edi ; pop esi ; fnstsw ax ;
//   pop ebx` (the inline call-expression compare schedules all three pops before fnstsw); the if-form gives the byte
//   `mov al,1` / `xor al,al` exits.
// The body is the shared header's inline definition; the CThing* sort rows (0x007FA450 and the others) expand it too.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_BODIES
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_LENGTH_HELPER
#define FABLE_RETAIL_CTHINGCOMPARE_BESTFORTARGETING2_BODIES
#define FABLE_RETAIL_TARGETING_THING_POINTER_ORDER
#define FABLE_RETAIL_TARGETING_THING_POINTER_ORDER_BODY
#include <math.h>
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCompare_BestForTargeting2.h"

namespace {
// Fidelity: scaffolding, not retail. Its address is taken so that the compiler writes the inline member out. Internal to this TU, never called.
typedef bool (CThingCompare_BestForTargeting2::*OrderFn)(const CThing*, const CThing*) const;
OrderFn EmitThingOrder() { return &CThingCompare_BestForTargeting2::operator(); }
}
