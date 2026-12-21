// CRegionMinimap::GetRegionMapExtents(C2DVectorI& topLeft, C2DExtentsI& extents) const -- report the region map box as its top-left corner and its width/height
// Leaf: ?GetRegionMapExtents@CRegionMinimap@@QBEXAAVC2DCoordI@@AAVC2DExtentsI@@@Z
// Name fix (PB1, kit PB1_HDRHOME_1): self respelt from the row-local stand-in ?GetRegionMapExtents@CRegionMinimap_GetRegionMapExtents@@..
//   to the Ego_r.pdb / FableWin.pdb spelling ?GetRegionMapExtents@CRegionMinimap@@QBEXAAVC2DCoordI@@AAVC2DExtentsI@@@Z that the landed
//   callers 0x00829C70, 0x00829CE0 and 0x0082A020 already bind. The body is engine/CRegionMinimap.h's inline GetRegionMapExtents, emitted as
//   the pick-any COMDAT through the address-of helper (rule-3 inline + address-of home); the copy in the landed 0x0066C7B0 object is
//   comdat_cmp IDENTICAL. Divergence: Ego_r C13 line records put the body in mini_map_region.cpp (lines 113-116); this tree's shared header
//   defines it inline, so the home is pick-any (identical copies).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066C6A0, length 45 bytes (`ret 8`). No callees.
// Layout: engine/CRegionMinimap.h (PDB names; the leading members agree with retail): RegionMapBox (C2DBoxI) TLX +0x04,
// TLY +0x08, BRX +0x0c, BRY +0x10.
// Shape: each result is a two-long value object assigned whole -- both words are loaded before either is stored, and
// the box is re-read for the extents because the first store may alias it (`mov edx,[ecx+4] ; ... mov esi,[ecx+8]`).
// The method is attached through a derived shell because the generated header is a plain layout struct.
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CREGIONMINIMAP
#include "engine/CRegionMinimap.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared header's inline CRegionMinimap::GetRegionMapExtents so this object emits it out of
// line as a pick-any COMDAT (retail 0x0066C6A0 is that out-of-line copy). Internal to this TU; never called.
void (CRegionMinimap::* ReferenceGetRegionMapExtents())(C2DCoordI&, C2DExtentsI&) const
{
    return &CRegionMinimap::GetRegionMapExtents;
}
}