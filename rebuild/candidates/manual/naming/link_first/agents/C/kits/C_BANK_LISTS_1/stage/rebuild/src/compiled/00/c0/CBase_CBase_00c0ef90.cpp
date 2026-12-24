// PKCTRList<CDeferredTrigger>::~PKCTRList() -- nothing to release: the store of the root table 0x012B1AB0 is all that is left
// Leaf: ??1?$PKCTRList@UCDeferredTrigger@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EF90, 7 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by the deleting destructor 0x00C0F380. Class: libpk/PKCTRList.h; the item is what the bank's member 0x00C0E9E0 adds to the list.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CDeferredTrigger;

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<CDeferredTrigger>::~PKCTRList();
