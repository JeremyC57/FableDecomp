// PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::IsLess -- whether the key of the first sound emitter is below that of the second
// Leaf: ?IsLess@?$PKCTRKeyedList@VCSoundEmitter@@VCEmitterKey@@$1?GetEmitterKey@1@QBEABV2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C270, 25 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B4510 (CEmitterKeyIndex) and 0x012B45A0, the keyed list below it. Classes: libpk/CEmitterLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?IsLess@CEmitterKeyIndex@@UBEHPAVCSoundEmitter@@0@Z.
#include "libpk/CEmitterLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::IsLess(const void* a, const void* b) const;
