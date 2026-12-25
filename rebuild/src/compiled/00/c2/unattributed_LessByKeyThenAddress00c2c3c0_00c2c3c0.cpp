// PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::IsLess -- the order of two of the sound emitters: by source, then by their own addresses
// Leaf: ?IsLess@?$PKCTRMultiKeyedList@VCSoundEmitter@@PAUCEmitterSource@@$1?GetSource@1@QBEABQAU2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C3C0, 29 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B45E8 (CEmitterSourceIndex) and 0x012B4558, the keyed list below it. Classes: libpk/CEmitterLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?LessBySourceThenAddress@CEmitterSourceIndex@@SG_NPBUSKeyed@@0@Z.
#include "libpk/CEmitterLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    const T* x = static_cast<const T*>(a);
    const T* y = static_cast<const T*>(b);
    if ((x->*Getter)() == (y->*Getter)())
        return x < y;
    return (x->*Getter)() < (y->*Getter)();
}

template int PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::IsLess(const void* a, const void* b) const;
