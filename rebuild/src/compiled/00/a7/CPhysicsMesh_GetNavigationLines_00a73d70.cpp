// CPhysicsMesh::GetNavigationLines(long level) -- the per-level navigation line array (12-byte CArray<C2DLineF> records at +0x48..+0x4C) for the level, falling back to the first one when the level is out of range
// Leaf: ?GetNavigationLines@CPhysicsMesh@@QBEABV?$CArray@VC2DLineF@@@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A73D70, length 52 bytes.
// Callees: none.
// C32X k1 respell (2026-12-12): the PDB returns a const reference (Ego_r / FableWin
//   ?GetNavigationLines@CPhysicsMesh@@QBEABV?$CArray@VC2DLineF@@@@J@Z; the landed pointer return mangled QBEPBV...), the spelling
//   the Codex row 0x00A12D20 calls.
// Shape: the record count is the byte difference times 0x2AAAAAAB with `sar edx,1` (= / 12) and is
// compared SIGNED with the level (`jge`), so size() is cast to `long`; both arms re-read the array start
// (`mov ecx,[ecx+48h]` / `mov eax,[ecx+48h]`) through the STLport vector's operator[].
// C32X k1 (2026-12-12): the row-local CPhysicsMesh / CRetailVector / C2DLineF models replaced by the shared engine/CPhysicsMesh.h
//   (NavigationLines typed CArray<CArray<C2DLineF> > at +0x48 under FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS); the object
//   is identical to the landed one apart from the respelt return type.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS               // NavigationLines typed CArray<CArray<C2DLineF> > at +0x48
#define FABLE_RETAIL_CPHYSICSMESH_GET_NAVIGATION_LINES_PASS32         // the const-reference GetNavigationLines declaration
#include "engine/CPhysicsMesh.h"

const CArray<C2DLineF>& CPhysicsMesh::GetNavigationLines(long level) const
{
    if (level < (long)NavigationLines.size())
        return NavigationLines[level];
    return NavigationLines[0];
}
