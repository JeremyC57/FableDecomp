// IDataStream::~IDataStream() -- nothing to release: puts the class table back
// Leaf: ??1IDataStream@@UAE@XZ
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ??1T@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31E80, 7 bytes. Unwind action of the constructor 0x00C31F60.
// Table (kit C_PKTABLES_1): 0x012B4E00 has two slots, 0 pure (0x00BFEA08) and 1 the deleting destructor 0x00C31E90; the class comes from libpk/IDataStream.h now.
#include "libpk/IDataStream.h"

namespace {
// Fidelity: scaffolding, not retail: this call, not expanded, makes the compiler write the inline destructor as a function.
#pragma inline_depth(0)
void EmitStreamDestructor(IDataStream* stream)
{
    stream->IDataStream::~IDataStream();
}
#pragma inline_depth()
}
