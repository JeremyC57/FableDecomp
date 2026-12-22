// CAmbientVoiceGainVisitor::~CAmbientVoiceGainVisitor() -- implicit destructor: only the base vtable store is left
// Leaf: ??1CAmbientVoiceGainVisitor@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C450A0, 7 bytes, thiscall.
// Identity: called by the deleting destructor 0x00C450B0, slot 1 of the vtable 0x012B7BBC, whose slot 0 0x00C44C40 is CAmbientVoiceGainVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B7BAC is left.
#include "libpk/CAmbientVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CAmbientVoiceGainVisitor& other)
{
    return new CAmbientVoiceGainVisitor(other);
}
}
