// Leaf: ??_GCVtable_012b4c20@@UAEPAXI@Z
// CVtable_012b4c20::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C30A70, oracle length 31 bytes.
// Table (kit C_PKTABLES_1): 0x012B4C20 has two slots: 0 the visit function, pure (0x00BFEA08), 1 this function. The class is the abstract visitor of libpk/CLoadLogVisitor.h;
//   the row had a local class with the destructor alone.
#include "libpk/CLoadLogVisitor.h"

namespace {
// Fidelity: scaffolding, not retail: the call of the inline destructor makes the compiler write the class table and this function.
void EmitVisitorDestructor(CVtable_012b4c20* visitor)
{
    visitor->CVtable_012b4c20::~CVtable_012b4c20();
}
}
