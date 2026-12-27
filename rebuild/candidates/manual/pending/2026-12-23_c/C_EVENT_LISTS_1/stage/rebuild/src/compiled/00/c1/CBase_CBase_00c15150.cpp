// PKCTRList<CSoundAtmosChannel>::~PKCTRList() -- nothing to release: the store of the root table 0x012B1AB0 is all that is left
// Leaf: ??1?$PKCTRList@VCSoundAtmosChannel@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15150, 7 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by the deleting destructor 0x00C15270, slot 4 of the table 0x012B2848. Class: libpk/PKCTRList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

class CSoundAtmosChannel;

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<CSoundAtmosChannel>::~PKCTRList();
