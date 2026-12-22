// CASuspendableProcess::~CASuspendableProcess() -- the compiler-generated destructor: a tail jump to ~CBaseClassNonCopyable 0x0099A300
// Leaf: ??1CASuspendableProcess@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A44610, 5 bytes.
// Name: Ego_r.pdb 0x00CB5D20 + FableWin.pdb 0x0323FD50. The type records of Ego_r.pdb, FableWin.pdb and Ego_d.pdb mark it compiler-generated; no vtable
//   store. Its caller 0x00A44620 is an unoptimised destructor, which calls it out of line and binds this spelling.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00458C66.
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CASUSPENDABLEPROCESS_IMPLICIT_DTOR
#include "engine/CASuspendableProcess.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
void EmitCASuspendableProcessDestructor(CASuspendableProcess* p)
{
    p->CASuspendableProcess::~CASuspendableProcess();
}
}
