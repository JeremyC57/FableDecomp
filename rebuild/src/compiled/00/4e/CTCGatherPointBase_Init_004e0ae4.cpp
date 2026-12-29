// CTCGatherPointBase::Init() -- empty in the base (derived gather points override it)
// Leaf: ?Init@CTCGatherPointBase@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0AE4, 1 byte `ret`, thiscall; no direct callers.
// Identity: slot 29 of CTCGatherPointBase's vtable 0x012421E4 (and CTCGatherPointRadialArea 0x012422E4); engine/CTCGatherPointBase.h maps
// slot 29 to 0x004E0AE4; Ego_r.pdb ?Init@CTCGatherPointBase@@MAEXXZ (one PDB, protected virtual).
// Size mode: 0x004E0AE4 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "fable_compiler.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CTCGatherPointBase.h"
void CTCGatherPointBase::Init()
{
}
