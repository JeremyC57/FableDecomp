// PKCTRList<CListItem>::~PKCTRList() -- the per-instance list destructor: nothing to release; the base CTypedListBase destructor's vtable
//   store (root vtable 0x012B1AB0) is all that remains (`mov dword ptr [ecx],12B1AB0h ; ret`: the list's own vptr store is dead)
// Leaf: ??1?$PKCTRList@UCListItem@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C098B0, 7 bytes. Called by PKCTRList<CListItem>'s scalar deleting destructor 0x00C09E00 (slot 4 of
//   the list's abstract vtable 0x012B1BC0, stored by its constructor 0x00C09DE0; slot 11 is the landed PKCTRList<CListItem>::GetFirst 0x00C09C40).
// Identity: DESCRIPTIVE-by-library (libpk has no PDB; the trace path names libpk\PKCTRList.h): libpk/PKCTRList.h
//   FABLE_RETAIL_PKCTRLIST_DTOR declares the out-of-line virtual destructor; its body is empty, defined here for the CListItem instance.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CListItem;                              // the item type of this list instance (as the landed forwarders 0x00C09C40 .. 0x00C09C80)

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<CListItem>::~PKCTRList();
