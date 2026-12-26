// PKCTRList<CSoundAtmos>::~PKCTRList() -- the per-instance list destructor: nothing to release; the base CTypedListBase destructor's vtable
//   store (root vtable 0x012B1AB0) is all that remains (`mov dword ptr [ecx],12B1AB0h ; ret`: the list's own vptr store is dead)
// Leaf: ??1?$PKCTRList@VCSoundAtmos@@@@UAE@XZ
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the item class was CEventScript; the list holds the atmospheres of the system, objects of the table 0x012B46FC (libpk/CSoundAtmos.h).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15160, 7 bytes. Called by PKCTRList<CSoundAtmos>'s scalar deleting destructor 0x00C15380 (slot 4 of the
//   list's abstract vtable 0x012B2888, stored by its constructor 0x00C15290; slot 11 is the landed PKCTRList<CSoundAtmos>::GetFirst 0x00C15330).
// Identity: DESCRIPTIVE-by-library (libpk has no PDB; the trace path names libpk\PKCTRList.h), as the landed PKCTRList<CListItem> row
//   0x00C098B0: libpk/PKCTRList.h FABLE_RETAIL_PKCTRLIST_DTOR declares the out-of-line virtual destructor; its body is empty, defined
//   here for the CSoundAtmos instance.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

class CSoundAtmos;              // the item type of this list instance (as the landed PKCTRList<CSoundAtmos>::GetFirst 0x00C15330)

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<CSoundAtmos>::~PKCTRList();
