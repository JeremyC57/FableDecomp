// PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@VCSoundEmitter@@VCEmitterKey@@$1?GetEmitterKey@1@QBEABV2@XZ@@UAEXPAV?$PKCTRList@VCSoundEmitter@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C1C0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B4510 (CEmitterKeyIndex) and 0x012B45A0, the keyed list below it. Classes: libpk/CEmitterLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?TransferAllFrom@CEmitterKeyIndex@@UAEXPAV?$PKCTRList@VCSoundEmitter@@@@@Z.
#include "libpk/CEmitterLists.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::TransferAllFrom(PKCTRList<CSoundEmitter>* source);
