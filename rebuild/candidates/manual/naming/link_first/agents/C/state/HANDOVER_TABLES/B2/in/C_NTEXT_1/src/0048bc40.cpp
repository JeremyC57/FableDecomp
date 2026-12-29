// CThing::IsIncludedInThingScans() const -- in the scans, activated, alive and not in limbo (the state bits of +0x91)
// Leaf: ?IsIncludedInThingScans@CThing@@QBE_NXZ
// Name: all three PDBs.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048BC40, 36 bytes.
// Most callers expand it; 0x005800D6, 0x005C0D9D, 0x0065F6DA and 0x0065F744 call it. Body: engine/CThing.h, the alive test as IsAlive().
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#include "engine/CThing.h"
namespace {
// Fidelity: scaffolding, not retail: takes the member's address, so the compiler emits the inline body.
typedef bool (CThing::*TScanTest)() const;
TScanTest GetScanTest() { return &CThing::IsIncludedInThingScans; }
TScanTest (*const s_emit)() = GetScanTest;
}
