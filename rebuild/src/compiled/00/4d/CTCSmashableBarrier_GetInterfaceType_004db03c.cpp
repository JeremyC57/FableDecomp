// CTCSmashableBase::GetInterfaceType() const -- the component's interface type: 78 (0x4E)
// Leaf: ?GetInterfaceType@CTCSmashableBase@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB03C, 4 bytes (`push 4Eh; pop eax; ret`).
// Name: Ego_r.pdb and FableWin.pdb, which have this function for the base class only. Slot 21 of the class's own table 0x0127185C (RTTI .?AVCTCSmashableBase@@);
//   CTCSmashableBarrier (0x0124017C) and CTCSmashableWindow (0x01240BA4) inherit it, and the row had the name of CTCSmashableBarrier before.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#pragma optimize("s", on)                                    // the unit is size-optimised (push / pop for the constant)
#include "engine/CTCSmashableBase.h"

ETCInterfaceType CTCSmashableBase::GetInterfaceType() const
{
    return TCI_SMASHABLE;
}
