// long CPersistContext_TransferableVector<class CDefIndex>::Size(void) -- the element count of the transferred vector
// Leaf: ?Size@?$CPersistContext_TransferableVector@VCDefIndex@@@@EAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074CD90, slot 0 of the vftable of CPersistContext_TransferableVector<CDefIndex>.
// Name evidence: FableWin.pdb 0x01BFF6C5 ?Size@?$CPersistContext_TransferableVector@VCDefIndex@@@@EAEJXZ; retail symbol map tier P1 (vt,cdx: the retail vftable slot = the donor vftable slot).
//   Was a shared stand-in spelling (group-1 collision). Form: the private Size override of engine/CPersistContext_TransferableVector.h,
//   template member definition + explicit instantiation (as the landed 0x0057F745 / 0x00CDD040).
#include "rebuild_abi.h"
#include "engine/CDefIndex.h"
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
long CPersistContext_TransferableVector<T>::Size()
{
    return TransVector->size();
}
template long CPersistContext_TransferableVector<CDefIndex >::Size();
