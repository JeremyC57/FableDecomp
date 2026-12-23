// CSingleItemTable::~CSingleItemTable() -- nothing to release: what is left is the vtable store of the abstract base (0x012B3444)
// Leaf: ??1CSingleItemTable@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F540, 7 bytes.
// Identity: called only by 0x00C35190, the deleting destructor in slot 11 of vtable 0x012B504C. The class does not delete its entry.
//   Descriptive (libpk, no PDB or RTTI).
#include "libpk/CItemTable.h"
CSingleItemTable::~CSingleItemTable()
{
}
