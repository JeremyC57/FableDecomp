// CTCInventoryMap::GetRelativePosOnMiniMap(CRegion& region, const C3DVector& position, C2DVector& relative) const -- place a world position on a region's mini-map graphic
// Leaf: ?GetRelativePosOnMiniMap@CTCInventoryMap@@IBEXAAVCRegion@@ABVC3DVector@@AAVC2DVector@@@Z
// Retail 0x005FBAA0, 634 bytes, thiscall, ret 0Ch, esp frame (speed TU, no pragmas).
// Callees: std::vector<long> copy ctor 0x00514160 (FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE), CTCBase::PeekWorld 0x00686A80,
// CWorld::PeekWorldMap vslot 13 (+0x34), CWorldMap::PeekMap vslot 19 (+0x4C), NInventory::CTCInventoryBase::GetMiniMapGraphic
// 0x005BEB57, CGraphicDataBank::GetGraphicFrameWidth/Height vslots 21/22 (+0x54/+0x58), free 0x00BFEA14 (vector dtor).
// Shape: copy region's map ids; bounds = first map's world rect, grown over the rest (unsigned index loop, size cached); relative =
// (position - topLeft) / extent, aspect-corrected by a two-float scale (scale[0] stays on the x87 stack, scale[1] lives in br's dead
// frame word [esp+24h]: the array is declared after the extents, so it packs into br's slot); then scaled by the region's mini-map
// scale, centred (-0.5) and sized by the mini-map graphic's frame size, plus the region's mini-map offset * scale.
// C2DCoordI user copy ctor (FABLE_RETAIL_C2DCOORDI_COPY) gives the dead `add eax,1D24h`. The scale array's 2-trip initialise loop
// (fully unrolled) is what puts VC7.1's X-line operand order at retail's `fld relative.X ; fmul scale`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb (protected).
// Thin row of 0x005FABA0 CTCInventoryMap::IsThingAsPosBeingDrawn: that file holds the text of the unit; devices and settings are named there.
#include "../src/compiled/00/5f/CTCInventoryMap_IsThingAsPosBeingDrawn_005faba0.cpp"
