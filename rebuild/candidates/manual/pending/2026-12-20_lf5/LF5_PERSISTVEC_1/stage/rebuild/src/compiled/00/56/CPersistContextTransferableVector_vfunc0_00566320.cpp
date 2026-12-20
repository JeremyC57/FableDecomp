// long CPersistContext_TransferableVector<int>::Size(void) -- the element count of the transferred vector
// Leaf: ?Size@?$CPersistContext_TransferableVector@H@@EAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00566320, slot 0 of the vftable of CPersistContext_TransferableVector<int>.
// Name evidence: Ego_r.pdb 0x006A2FA0 + FableWin.pdb 0x022FCA90 ?Size@?$CPersistContext_TransferableVector@H@@EAEJXZ; retail symbol map tier P1 (vt,cdxr: the retail vftable slot = the donor vftable slot).
//   Was a shared stand-in spelling (group-1 collision). Form: the private Size override of engine/CPersistContext_TransferableVector.h,
//   template member definition + explicit instantiation (as the landed 0x0057F745 / 0x00CDD040).
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
long CPersistContext_TransferableVector<T>::Size()
{
    return TransVector->size();
}
template long CPersistContext_TransferableVector<int >::Size();
