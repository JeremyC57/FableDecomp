// CTCGatherPointBase::OnSerialiseLeaf(CPersistContext&) -- empty in the base (derived gather points serialise their own fields)
// Leaf: ?OnSerialiseLeaf@CTCGatherPointBase@@MAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0AE5, 3 bytes `ret 4`, thiscall; no direct callers.
// Identity: slot 30 of CTCGatherPointBase's vtable 0x012421E4 (and CTCGatherPointBuilding 0x01242264); engine/CTCGatherPointBase.h maps
// slot 30 to 0x004E0AE5; Ego_r.pdb ?OnSerialiseLeaf@CTCGatherPointBase@@MAEXAAVCPersistContext@@@Z (one PDB, protected virtual).
// Size mode: 0x004E0AE5 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "fable_compiler.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CTCGatherPointBase.h"
void CTCGatherPointBase::OnSerialiseLeaf(CPersistContext&)
{
}
