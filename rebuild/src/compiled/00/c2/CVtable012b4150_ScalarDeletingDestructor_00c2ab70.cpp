// Leaf: ??_GCVtable_012b4150@@UAEPAXI@Z
// CVtable_012b4150::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2AB70, oracle length 31 bytes.
// Table (kit C_PKTABLES_1): 0x012B4150 has two slots: 0 the visit function, pure (0x00BFEA08), 1 this function. The class is the abstract visitor of libpk/CResourceVisitors.h;
//   the row had a local class with the destructor alone.
#include "libpk/CResourceVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: the call of the inline destructor makes the compiler write the class table and this function.
void EmitVisitorDestructor(CVtable_012b4150* visitor)
{
    visitor->CVtable_012b4150::~CVtable_012b4150();
}
}
