// CSoundResourceResetVisitor::~CSoundResourceResetVisitor() -- implicit destructor: only the base vtable store is left
// Leaf: ??1CSoundResourceResetVisitor@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AB40, 7 bytes, thiscall, plain `ret`.
// Identity: called by the deleting destructor in slot 1 of vtable 0x012B4168 and by one EH unwind funclet; slot 0 of the table is 0x00C2A450, landed as CSoundResourceResetVisitor::Visit.
//   libpk has no PDB or RTTI; the class name is descriptive (landed on the same table).
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B4150 is left.
// Naming (GEN5, 2026-12-22, kit GEN_VIS_1): the self was the stand-in ??1T@@QAE@XZ.
#include "libpk/CResourceVisitors.h"   // descriptive libpk model

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the implicit destructor out of line as a pick-any COMDAT. File-local; never called.
void EmitVisitorDestructor(CSoundResourceResetVisitor* visitor)
{
    visitor->CSoundResourceResetVisitor::~CSoundResourceResetVisitor();
}
}
