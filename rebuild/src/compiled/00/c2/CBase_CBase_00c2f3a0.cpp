// PKCTRList<CEventRecord>::~PKCTRList() -- the per-instance list destructor: nothing to release; the base CTypedListBase destructor's vtable
//   store (root vtable 0x012B1AB0) is all that remains (`mov dword ptr [ecx],12B1AB0h ; ret`: the list's own vptr store is dead)
// Leaf: ??1?$PKCTRList@UCEventRecord@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2F3A0, 7 bytes. Called by PKCTRList<CEventRecord>'s scalar deleting destructor 0x00C2F7B0 (slot 4 of the
//   list's abstract vtable 0x012B4A18, stored by its constructor 0x00C2F6C0; slot 11 is the landed PKCTRList<CEventRecord>::GetFirst 0x00C2F760).
// Identity: DESCRIPTIVE-by-library (libpk has no PDB; the trace path names libpk\PKCTRList.h), as the landed PKCTRList<CListItem> row
//   0x00C098B0: libpk/PKCTRList.h FABLE_RETAIL_PKCTRLIST_DTOR declares the out-of-line virtual destructor; its body is empty, defined
//   here for the CEventRecord instance.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CEventRecord;             // the item type of this list instance (as the landed PKCTRList<CEventRecord>::GetFirst 0x00C2F760)

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<CEventRecord>::~PKCTRList();
