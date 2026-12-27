// Leaf: ??_GCVtable_012b7bac@@UAEPAXI@Z
// CVtable_012b7bac::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C450D0, oracle length 31 bytes.
// Table (kit C_PKTABLES_1): 0x012B7BAC has two slots: 0 the visit function, pure (0x00BFEA08), 1 this function. The class is the abstract visitor of libpk/CAmbientVisitors.h;
//   the row had a local class with the destructor alone.
#include "libpk/CAmbientVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: the call of the inline destructor makes the compiler write the class table and this function.
void EmitVisitorDestructor(CVtable_012b7bac* visitor)
{
    visitor->CVtable_012b7bac::~CVtable_012b7bac();
}
}
