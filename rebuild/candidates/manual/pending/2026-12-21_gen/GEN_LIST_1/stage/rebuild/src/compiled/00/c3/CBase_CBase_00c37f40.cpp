// PKCTRList<CAmbientSource>::~PKCTRList() -- nothing to release: the store of the base table 0x012B1AB0 (CTypedListBase) is all that is left
// Leaf: ??1?$PKCTRList@VCAmbientSource@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37F40, 7 bytes. Called by the deleting destructor 0x00C38040 in slot 4 of the abstract list vtable 0x012B5298.
// Identity (descriptive; libpk has no PDB or RTTI): the item type is that of the landed PKCTRList<CAmbientSource>::ForEach 0x00C38070 in slot 10 of the same table.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

class CAmbientSource;           // the item type: the landed PKCTRList<CAmbientSource>::ForEach 0x00C38070 in slot 10 of the same table

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<CAmbientSource>::~PKCTRList();
