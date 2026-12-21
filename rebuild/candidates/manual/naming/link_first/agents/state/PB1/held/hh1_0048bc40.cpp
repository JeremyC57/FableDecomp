// CThing::IsIncludedInThingScans @ 0x0048bc40
// Leaf: ?IsIncludedInThingScans@CThing@@QBE_NXZ
// Name fix (PB1, kit PB1_HDRHOME_1): self respelt from the made-up free function ?CThing_IsIncludedInThingScans@@YIHPAVCThing@@@Z to the
//   Ego_r.pdb spelling ?IsIncludedInThingScans@CThing@@QBE_NXZ that its landed callers (0x005800D6, 0x005C0D9D, 0x0065F6DA, 0x0065F744)
//   already bind. Ego_r line records put the body in thing.hpp (line 280), so it is a header inline: the row emits engine/CThing.h's inline
//   IsIncludedInThingScans (FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE) as the pick-any COMDAT through the address-of helper (rule-3 inline +
//   address-of home); the copy in the landed 0x00488620 object is comdat_cmp IDENTICAL. The local CThing model is gone.
// Reads flags byte at this+0x91. Returns 1 iff bits: 0x04 set, 0x08 set, 0x01 clear, 0x20 clear.
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#include "engine/CThing.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared header's inline CThing::IsIncludedInThingScans so this object emits it out of
// line as a pick-any COMDAT (retail 0x0048BC40 is that out-of-line copy). Internal to this TU; never called.
bool (CThing::* ReferenceIsIncludedInThingScans())(void) const
{
    return &CThing::IsIncludedInThingScans;
}
}