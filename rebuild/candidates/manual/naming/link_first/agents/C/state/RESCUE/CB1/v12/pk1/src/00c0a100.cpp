// Leaf: ??_GCVtable_012b1c90@@UAEPAXI@Z
// CVtable_012b1c90::`scalar deleting destructor'(unsigned int) -- empty virtual destructor, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0A100, oracle length 31 bytes.
// Table (kit C_PKTABLES_1): 0x012B1C90 has two slots: 0 the visit function, pure (0x00BFEA08), 1 this function. The class is the abstract visitor of libpk/PKCTRList.h;
//   the row had a local class with the destructor alone.
#define FABLE_RETAIL_EVENT_VISITORS_PASS33
#include "libpk/PKCTRList.h"

namespace {
// Fidelity: scaffolding, not retail: the call of the inline destructor makes the compiler write the class table and this function.
void EmitVisitorDestructor(CVtable_012b1c90* visitor)
{
    visitor->CVtable_012b1c90::~CVtable_012b1c90();
}
}
