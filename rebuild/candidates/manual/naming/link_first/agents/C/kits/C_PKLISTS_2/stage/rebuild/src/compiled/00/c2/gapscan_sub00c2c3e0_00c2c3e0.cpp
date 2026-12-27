// PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::IsKeyEqual -- whether the sound emitter has the source given as the key
// Leaf: ?IsKeyEqual@?$PKCTRMultiKeyedList@VCSoundEmitter@@PAUCEmitterSource@@$1?GetSource@1@QBEABQAU2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C3E0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B45E8 (CEmitterSourceIndex) and 0x012B4558, the keyed list below it. Classes: libpk/CEmitterLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyEqual_00c2c3e0@@YG_NPAUA@@PAUB@@@Z.
#include "libpk/CEmitterLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::IsKeyEqual(const void* key, const void* item) const;
