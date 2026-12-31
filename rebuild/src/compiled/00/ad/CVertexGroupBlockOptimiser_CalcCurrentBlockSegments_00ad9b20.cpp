// CVertexGroupBlockOptimiser::CalcCurrentBlockSegments() -- reset the per-block segment indices to -1 and the segment group list, then paint one new segment from every remaining block that no segment has claimed yet
// Leaf: ?CalcCurrentBlockSegments@CVertexGroupBlockOptimiser@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD9B20, 494 bytes + int3, plain `ret`.
// ?CalcCurrentBlockSegments@CVertexGroupBlockOptimiser@@AAEXXZ (no arguments, it resets CurrentBlockSegmentIndices /
// CurrentBlockSegmentGroups / CurrentBlockSegmentCount and calls PaintCurrentBlockSegment(unsigned long) per segment).
// Callees: vector<long>::resize(size_type, const long&) @ 0x004428F0, STLport __copy for CVertexGroupBlock @ 0x00ADC0D0 and
// _Destroy range @ 0x00ADC190 (the inlined clear), vector<CVertexGroupBlock>::reserve @ 0x00ADCB90, malloc @ 0x00BFEA0E
// (the empty map's header node), CArray<unsigned long> copy constructor @ 0x00535470, map copy constructor @ 0x00A96E40,
// vector<CVertexGroupBlock>::_M_insert_overflow @ 0x00ADCE60, _Rb_tree::_M_erase @ 0x004507A1, free @ 0x00BFEA14,
// PaintCurrentBlockSegment(unsigned long) @ 0x00AD9380.
// Layout (retail, STLport containers 12 bytes, lists 4 bytes; the PDB view uses 16/12-byte containers): InputList +0x00
// (CArray<CVertexGroupBlock>), OptimalBlockList +0x0c, Blocks +0x10, CurrentBlock +0x14, RemainingBlocks +0x18 (byte per
// block), CurrentBlockSegmentGroups +0x24, CurrentBlockSegmentIndices +0x30, CurrentBlockSegmentCount +0x3c.
// The function stands in the file of the constructor 0x00AD9030, taken in below.
#include "../src/compiled/00/ad/CVertexGroupBlock_CVertexGroupBlock_00ad9030.cpp"
