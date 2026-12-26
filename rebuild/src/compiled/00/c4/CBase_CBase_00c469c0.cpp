// PKCTRList<SRegionNode>::~PKCTRList() -- nothing to release: the store of the root table 0x012B1AB0 is all that is left
// Leaf: ??1?$PKCTRList@USRegionNode@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C469C0, 7 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by the deleting destructor 0x00C46AC0.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct SRegionNode;

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<SRegionNode>::~PKCTRList();
