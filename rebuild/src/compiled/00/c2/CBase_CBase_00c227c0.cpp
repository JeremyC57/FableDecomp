// PKCTRList<CStreamBuffer>::~PKCTRList() -- nothing to release: the store of the root table 0x012B1AB0 (CTypedListBase) is all that is left
// Leaf: ??1?$PKCTRList@UCStreamBuffer@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C227C0, 7 bytes. One caller, the deleting destructor 0x00C23990 in slot 4 of the class table 0x012B3A38.
// Identity: descriptive, libpk has no PDB or RTTI; the class template is that of the landed list rows (libpk/PKCTRList.h, 0x00C2F380 has the same form).
// Naming (kit C_LISTDEL_1): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CStreamBuffer;

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<CStreamBuffer>::~PKCTRList();
