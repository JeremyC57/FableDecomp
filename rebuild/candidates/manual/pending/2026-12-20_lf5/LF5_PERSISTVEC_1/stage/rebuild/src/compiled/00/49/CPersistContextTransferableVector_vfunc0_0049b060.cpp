// long CPersistContext_TransferableVector<class CCharString>::Size(void) -- the element count of the transferred vector
// Leaf: ?Size@?$CPersistContext_TransferableVector@VCCharString@@@@EAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049B060, slot 0 of the vftable of CPersistContext_TransferableVector<CCharString>.
// Name evidence: FableWin.pdb 0x018B9130 ?Size@?$CPersistContext_TransferableVector@VCCharString@@@@EAEJXZ; retail symbol map tier P1 (vt,cdx: the retail vftable slot = the donor vftable slot).
//   Was a shared stand-in spelling (group-1 collision). Form: the private Size override of engine/CPersistContext_TransferableVector.h,
//   template member definition + explicit instantiation (as the landed 0x0057F745 / 0x00CDD040).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
long CPersistContext_TransferableVector<T>::Size()
{
    return TransVector->size();
}
template long CPersistContext_TransferableVector<CCharString >::Size();
