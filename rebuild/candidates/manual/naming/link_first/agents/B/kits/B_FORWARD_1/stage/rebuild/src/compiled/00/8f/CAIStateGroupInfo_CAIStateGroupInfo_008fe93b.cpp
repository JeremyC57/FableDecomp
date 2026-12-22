// CAIStateGroupInfo::~CAIStateGroupInfo() -- the out-of-line copy of the inline destructor: a tail jump to ~CCharString 0x0099EAE0
// Leaf: ??1CAIStateGroupInfo@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FE93B, 5 bytes.
// Name: FableWin.pdb 0x02B1E425 (one PDB name set). The atexit thunk 0x0122A20A passes this address to the vector destructor iterator, and the
//   initializer of CAIBrain::StateGroupInfo 0x0121F86F holds the same pick-any copy.
// Form: the shared header's inline destructor with an emission harness.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CAIStateGroupInfo.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the inline destructor (the row's leaf) as its COMDAT. Never called.
void EmitCAIStateGroupInfoDestructor(CAIStateGroupInfo* p)
{
    p->CAIStateGroupInfo::~CAIStateGroupInfo();
}
}
