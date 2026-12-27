// PKCTRUnkeyedList<CSoundResource>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRUnkeyedList@UCSoundResource@@@@UAEXPAV?$PKCTRList@UCSoundResource@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C45440, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B7CE8 (CAmbientSoundList) and 0x012B7C58, the list class below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?TransferAllFrom@CAmbientSoundList@@UAEXPAV?$PKCTRList@UCSoundResource@@@@@Z.
#include "libpk/CResourceLists.h"

template <class T>
void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRUnkeyedList<CSoundResource>::TransferAllFrom(PKCTRList<CSoundResource>* source);
