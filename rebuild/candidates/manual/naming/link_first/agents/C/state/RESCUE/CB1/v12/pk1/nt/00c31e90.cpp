// IDataStream::`scalar deleting destructor'(unsigned int) -- the inline empty destructor puts the class table back, then operator delete when bit 0 is set
// Leaf: ??_GIDataStream@@UAEPAXI@Z
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ??_GCVtable_012b4e00@@UAEPAXI@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31E90, 31 bytes, slot 1 of the class table.
// Table (kit C_PKTABLES_1): 0x012B4E00 has two slots, 0 pure (0x00BFEA08) and 1 the deleting destructor 0x00C31E90; the class comes from libpk/IDataStream.h now.
#include "libpk/IDataStream.h"

namespace {
// Fidelity: scaffolding, not retail: the call of the inline destructor makes the compiler write the class table and this function.
void EmitStreamDestructor(IDataStream* stream)
{
    stream->IDataStream::~IDataStream();
}
}
