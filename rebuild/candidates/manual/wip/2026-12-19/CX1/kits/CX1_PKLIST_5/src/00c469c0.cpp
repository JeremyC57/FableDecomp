// PKCTRList<SRegionNode>::~PKCTRList() -- the per-instance list destructor: nothing to release; the base CTypedListBase destructor's vtable
//   store (root vtable 0x012B1AB0) is all that remains (`mov dword ptr [ecx],12B1AB0h ; ret`: the list's own vptr store is dead)
// Leaf: ??1?$PKCTRList@USRegionNode@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C469C0, 7 bytes. Called by PKCTRList<SRegionNode>'s scalar deleting destructor 0x00C46AC0 (slot 4 of the
//   list's abstract vtable 0x012B7D68, stored by its constructor 0x00C469D0; slot 11 is the landed PKCTRList<SRegionNode>::GetFirst 0x00C46A70).
// Identity: DESCRIPTIVE-by-library (libpk has no PDB; the trace path names libpk\PKCTRList.h), as the landed PKCTRList<CListItem> row
//   0x00C098B0: libpk/PKCTRList.h FABLE_RETAIL_PKCTRLIST_DTOR declares the out-of-line virtual destructor; its body is empty, defined
//   here for the SRegionNode instance.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct SRegionNode;              // the item type of this list instance (as the landed PKCTRList<SRegionNode>::GetFirst 0x00C46A70)

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<SRegionNode>::~PKCTRList();
