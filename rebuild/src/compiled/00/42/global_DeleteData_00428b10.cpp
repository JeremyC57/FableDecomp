// CCountedPointer<NUISystem::CComponent>::DeleteData(void* data) -- the counted pointer's deleter for this type: deletes the component through slot 0 of its class table, does nothing for a null pointer
// Leaf: ?DeleteData@?$CCountedPointer@VCComponent@NUISystem@@@@SIXPAX@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00428B10, 11 bytes, static __fastcall. Reset 0x00429C6F (at 0x00429C95) and the constructor 0x00429C15 (at 0x00429C36) store its address as the
//   count block's DeleteFunc.
// Shape: the body of engine/CCountedPointer.h, as an explicit instantiation. The class must be complete, so that `delete` finds its virtual destructor.
#include "engine/NUISystem_CComponent.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NUISystem::CComponent>::DeleteData(void* data);
