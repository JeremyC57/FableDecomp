// PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRMultiKeyedList@VCSoundEmitter@@PAUCEmitterSource@@$1?GetSource@1@QBEABQAU2@XZ@@UAEXPAV?$PKCTRList@VCSoundEmitter@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C310, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B45E8 (CEmitterSourceIndex) and 0x012B4558, the keyed list below it. Classes: libpk/CEmitterLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?TransferAllFrom@CEmitterSourceIndex@@UAEXPAV?$PKCTRList@VCSoundEmitter@@@@@Z.
#include "libpk/CEmitterLists.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::TransferAllFrom(PKCTRList<CSoundEmitter>* source);
