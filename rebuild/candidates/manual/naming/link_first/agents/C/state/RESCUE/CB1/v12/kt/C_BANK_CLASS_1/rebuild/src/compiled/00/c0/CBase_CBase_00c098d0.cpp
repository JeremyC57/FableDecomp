// PKCTRList<CStreamSoundBank>::~PKCTRList() -- nothing to release: the store of the root table 0x012B1AB0 is all that is left
// Leaf: ??1?$PKCTRList@VCStreamSoundBank@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C098D0, 7 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by the deleting destructor 0x00C09F10, slot 4 of the table 0x012B1C00. Class: libpk/PKCTRList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

class CStreamSoundBank;

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<CStreamSoundBank>::~PKCTRList();
