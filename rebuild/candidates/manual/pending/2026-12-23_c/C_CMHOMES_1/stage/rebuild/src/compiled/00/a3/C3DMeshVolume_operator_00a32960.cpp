// C3DMeshVolume::operator=(const C3DMeshVolume& other) -- memberwise assignment: the leading part through its out-of-line operator=, then the counted pointer (release the old block, adopt, add-ref)
// Leaf: ??4C3DMeshVolume@@QAEAAV0@ABV0@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00a32960, 80 bytes, thiscall, `ret 4`.
// Identity (proven): Ego_r.pdb ??4C3DMeshVolume@@QAEAAV0@ABV0@@Z (bound in reloc_bindings); Ego_r.pdb members Name (CCharString) and ConvexVolume (CCountedPointer<CContainmentVolume>, +4); callers the pair<long, C3DMeshVolume> heap / insertion helpers 0x00A331B0 / 0x00A33250 / 0x00A333A0.
// Callees: CCharString::operator=(const CCharString&) 0x0099EFB0, operator delete 0x00BFE9BC (the old count block); CCountedPointer's operator= inline.
// Shape: both PDBs flag it compiler-generated (compgen=1). The body is written out in the class (engine/C3DMeshVolume.h, FABLE_RETAIL_C3DMESHVOLUME_ASSIGN);
//   the function here is the compiler's out-of-line copy of it, a pick-any COMDAT, as in the objects that assign mesh volumes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DMESHVOLUME_ASSIGN
#include "engine/C3DMeshVolume.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's inline operator= out of line. File-local; never called.
void EmitC3DMeshVolumeAssign(C3DMeshVolume& volume, const C3DMeshVolume& other)
{
    volume = other;
}
}
