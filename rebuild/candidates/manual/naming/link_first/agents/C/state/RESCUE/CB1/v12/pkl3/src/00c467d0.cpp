// CRegionMap::CRegionMap(float radius, float cellSize) -- build the ambient region map: the node allocator (+0x00) and the region list over it (+0x04, out of line), the cell size (+0x34) and radius (+0x38), then walk every grid cell within radius / cellSize with a stack collector that interns the cells' regions into the list
// Leaf: ??0CRegionMap@@QAE@MM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C467D0, 136 bytes, __thiscall `ret 8`, returns this, EH-framed (state 0 = the region list).
// Identity (sweep1, 2026-10-25; FINDINGS chunk 439 "0xC467D0 CGuiVarTransferFloat = CRegionMap ctor"): its caller 0x00C37050
//   builds a stack object with it (0x00C370CF), hands that object to the landed CRegionSnapshot constructor 0x00C46400
//   (`const CRegionMap&`) and destroys it with the landed CRegionMap::~CRegionMap 0x00C46860 (0x00C37112); the second caller
//   0x00C36D16 is the same pattern. The layout is the one that destructor and agent439's GetCellSize 0x00C465E0 (+0x34) read.
//   Descriptive names (no PDB covers libpk).
// Label correction: the landed row was CGuiVarTransferFloat::CGuiVarTransferFloat(float, CGuiFloat) (propagated), which modelled the
//   allocator's vtable as the class's own, the list as a "transfer base" and the CGridCircle walker temporary as a `Bind` call
//   on a by-value wrapper argument. VC7.1 builds the walker temporary in the dead `cellSize` argument slot by itself (`lea ecx,[esp+34h]`).
// Naming: the region-list type is named descriptively here; agent439's 0x00C46860 calls it PKCTRList<SRegionNode>, but its vtable
//   0x012B7DF8 holds none of the libpk PKCTRList.h asserts (see NOTES.md).
// Callees: CRegionList::CRegionList 0x00C46CE0 (with the allocator, i.e. `this`), CGridCircle::CGridCircle 0x00C46900 (radius /
//   cellSize, &collector); the inline allocator and collector constructors store vtables 0x012B2F60 and 0x012B7D64 (the abstract
//   CCellVisitor base's own store is dead and dropped).
// Table (kit C_PKLISTS_3, 2026-12-25): the row writes 0x012B2F60 of PKCTRAllocator and 0x012B7D64 of CRegionCollector through libpk/CRegionMap.h; before with local classes whose
//   slots had other names than their homes 0x00C19640, 0x00C19650 and 0x00C466F0.
#include "libpk/CRegionMap.h"

CRegionMap::CRegionMap(float radius, float cellSize)
    : m_regions(&m_allocator)
{
    m_cellSize = cellSize;
    m_radius = radius;
    CRegionCollector collector(&m_regions, cellSize);
    CGridCircle(radius / cellSize, &collector);
}
