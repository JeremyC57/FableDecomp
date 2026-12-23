// PKCTRList<CItem>::~PKCTRList() -- the per-instance list destructor: nothing to release; the base CTypedListBase destructor's vtable
//   store (root vtable 0x012B1AB0) is all that remains (`mov dword ptr [ecx],12B1AB0h ; ret`: the list's own vptr store is dead)
// Leaf: ??1?$PKCTRList@UCItem@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C098B0, 7 bytes. Called by PKCTRList<CItem>'s scalar deleting destructor 0x00C09E00 (slot 4 of
//   the list's abstract vtable 0x012B1BC0, stored by its constructor 0x00C09DE0; slot 11 is the landed PKCTRList<CItem>::GetFirst 0x00C09C40).
// Identity: DESCRIPTIVE-by-library (libpk has no PDB; the trace path names libpk\PKCTRList.h): libpk/PKCTRList.h
//   FABLE_RETAIL_PKCTRLIST_DTOR declares the out-of-line virtual destructor; its body is empty, defined here for the CItem instance.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item type was CListItem, a second model of CItem (libpk/CItem.h).
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CItem;                              // the item type of this list instance (as the landed forwarders 0x00C09C40 .. 0x00C09C80)

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<CItem>::~PKCTRList();
