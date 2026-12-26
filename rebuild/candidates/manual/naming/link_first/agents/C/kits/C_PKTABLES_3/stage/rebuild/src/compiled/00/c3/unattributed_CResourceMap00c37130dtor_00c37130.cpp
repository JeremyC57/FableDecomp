// CGridCursor::~CGridCursor() -- deletes its cells and leaves the registry
// Leaf: ??1CGridCursor@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37130, 131 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Counterpart of the constructor 0x00C372C0. Class: libpk/CGridCursor.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??1CResourceMap_00c37130@@QAE@XZ.
void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#include "libpk/CResourceRegistry.h"

CGridCursor::~CGridCursor()
{
    if (Cells) {
        delete Cells;
        Cells = 0;
    }
    World->m_cursors.Remove(this);
}
