// CPersistContext_TransferableVector<CHeroMarriageInfo>::Size() -- the element count of the transferred vector
// Leaf: ?Size@?$CPersistContext_TransferableVector@VCHeroMarriageInfo@@@@EAEJXZ
// Header port (NF527, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private Size override (slot 0) of engine/
//   CPersistContext_TransferableVector.h (Ego_r / FableWin ?Size@?$CPersistContext_TransferableVector@<T>@@EAEJXZ, member TransVector +4),
//   in the landed 0x00615920 / 0x006C5080 form (template member definition + explicit instantiation). Was the row-local model's
//   ?vfunc_0@CPersistContext_TransferableVector@@QAEJXZ.
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0057F745, slot 0 of the vftable (??_7?$CPersistContext_TransferableVector@VCHeroMarriageInfo@@@@6B@#0).
#include "engine/CHeroMarriageInfo.h"
#include "engine/CPersistContext_TransferableVector.h"
#pragma optimize("s",on)
template <class T>
long CPersistContext_TransferableVector<T>::Size()
{
    return TransVector->size();
}
template long CPersistContext_TransferableVector<CHeroMarriageInfo >::Size();
