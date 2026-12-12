// CGridCursor::UpdateRadius() -- EH-framed: fetches the maximum item radius (@ 0x00C37000, kept in a frame slot) and, when it differs from the cached radius at +8, deletes the region snapshot at +0xc (destructor @ 0x00C463A0 then the allocator), caches the radius, and for a non-zero radius builds a 0x3c-byte region map on the frame (@ 0x00C467D0 from the radius and the cell size at +4; destructor @ 0x00C46860, state 0) and allocates a fresh 12-byte snapshot from it (null-checked `new`, state 1 frees it if the constructor @ 0x00C46400 throws)
// Leaf: ?UpdateRadius@CGridCursor@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C37050, oracle length 215 bytes. Built under /EHsc.
// Identity (descriptive, style): libpk has no PDB or RTTI; CGridCursor::Update 0x00C371C0 clears RadiusDirty (+0x4C)
//   and calls this. The CRegionMap(radius, cellSize) and CRegionSnapshot(const CRegionMap&) constructors are the landed
//   0x00C467D0 / 0x00C46400. C32X s4ai: cursor, map and snapshot from the shared libpk headers (was
//   CScriptVar_00c37050::UpdateFloatVariable, a propagated label, with address-named classes).
void* __cdecl operator new(unsigned int size);
void __cdecl operator delete(void* block);
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursorOwners.h"

void CGridCursor::UpdateRadius()
{
    float radius = GetMaxRadius();
    if (radius != Radius) {
        delete Cells;
        Radius = radius;
        Cells = 0;
        if (radius != 0.0f) {
            CRegionMap map(radius, CellSize);
            Cells = new CRegionSnapshot(map);
        }
    }
}
