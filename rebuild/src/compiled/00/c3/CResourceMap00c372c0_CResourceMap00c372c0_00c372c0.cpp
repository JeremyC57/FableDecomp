// CGridCursor::CGridCursor(CResourceRegistry* world, float cellSize) -- a cursor without cells that adds itself to the cursors of the registry
// Leaf: ??0CGridCursor@@QAE@PAVCResourceRegistry@@M@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C372C0, 134 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. The registry's list at +0x08 takes it (table 0x012B4460, whose key is the cell size at +0x04). Class: libpk/CGridCursor.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CResourceMap_00c372c0@@QAE@PAUCOwner_00c372c0@@PAX@Z.
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#include "libpk/CResourceRegistry.h"

CGridCursor::CGridCursor(CResourceRegistry* world, float cellSize)
    : World(world), CellSize(cellSize), Radius(0.0f), Cells(0), Items(0), RadiusDirty(true)
{
    World->m_cursors.Add(this);
}
