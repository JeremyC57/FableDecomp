// Leaf: ??_GCVtable_012b3804@@UAEPAXI@Z
// CVtable_012b3804::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C22E00, oracle length 31 bytes.
// Table (kit C_PKTABLES_1): 0x012B3804 has two slots: 0 the visit function, pure (0x00BFEA08), 1 this function. The class is the abstract visitor of libpk/CSoundEventSetVisitors.h;
//   the row had a local class with the destructor alone.
#include "libpk/CSoundEventSetVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: the call of the inline destructor makes the compiler write the class table and this function.
void EmitVisitorDestructor(CVtable_012b3804* visitor)
{
    visitor->CVtable_012b3804::~CVtable_012b3804();
}
}
