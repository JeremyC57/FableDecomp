// long CPersistContext_TransferableVector<enum CHeroLogBook::CHeroLogBookEntry::ECategory>::Size(void) -- the element count of the transferred vector
// Leaf: ?Size@?$CPersistContext_TransferableVector@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@@EAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006144B0, slot 0 of the vftable of CPersistContext_TransferableVector<CHeroLogBook::CHeroLogBookEntry::ECategory>.
// Name evidence: FableWin.pdb 0x020C8CB0 ?Size@?$CPersistContext_TransferableVector@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@@EAEJXZ; retail symbol map tier P1 (vt,cdx: the retail vftable slot = the donor vftable slot).
//   Was a shared stand-in spelling (group-1 collision). Form: the private Size override of engine/CPersistContext_TransferableVector.h,
//   template member definition + explicit instantiation (as the landed 0x0057F745 / 0x00CDD040).
#include "engine/CHeroLogBook.h"
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
long CPersistContext_TransferableVector<T>::Size()
{
    return TransVector->size();
}
template long CPersistContext_TransferableVector<CHeroLogBook::CHeroLogBookEntry::ECategory >::Size();
