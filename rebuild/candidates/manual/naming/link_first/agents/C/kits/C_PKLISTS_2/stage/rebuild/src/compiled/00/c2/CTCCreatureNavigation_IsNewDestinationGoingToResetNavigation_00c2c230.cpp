// PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::FindByKey -- asks the container (+4, its slot 8) for the first sound emitter with this key
// Leaf: ?FindByKey@?$PKCTRKeyedList@VCSoundEmitter@@VCEmitterKey@@$1?GetEmitterKey@1@QBEABV2@XZ@@UAEPAVCSoundEmitter@@ABVCEmitterKey@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C230, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B4510 (CEmitterKeyIndex) and 0x012B45A0, the keyed list below it. Classes: libpk/CEmitterLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?ForwardToMemberVirtual_00c2c230@T@@QAEXH@Z.
#include "libpk/CEmitterLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CSoundEmitter* PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::FindByKey(const CEmitterKey& key);
