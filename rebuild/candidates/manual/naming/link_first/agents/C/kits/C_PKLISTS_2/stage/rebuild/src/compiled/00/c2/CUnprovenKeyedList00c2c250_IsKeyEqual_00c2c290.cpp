// PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::IsKeyEqual -- whether the sound emitter has the key given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@VCSoundEmitter@@VCEmitterKey@@$1?GetEmitterKey@1@QBEABV2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C290, 22 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B4510 (CEmitterKeyIndex) and 0x012B45A0, the keyed list below it. Classes: libpk/CEmitterLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?IsKeyEqual@CEmitterKeyIndex@@UBEHPBVCEmitterKey@@PAVCSoundEmitter@@@Z.
#include "libpk/CEmitterLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::IsKeyEqual(const void* key, const void* item) const;
